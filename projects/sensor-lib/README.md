# sensor-lib

A header-only C++17 library for reading and summarising IMU recordings from `sensor-receiver`. It loads a CSV, computes per-channel statistics, and cuts the signal into overlapping windows, either all at once or one sample at a time with a fixed-size buffer.

Built as the Phase 3 project of my C++ course (STL, templates, RAII). It is the C++ twin of my Python dataset pipeline.

## Features

- **CSV loader**: skips the header, handles `\r\n` line endings, and counts bad rows instead of stopping.
- **Per-channel statistics**: minimum, maximum, mean and standard deviation for `ax ay az gx gy gz`.
- **Batch windows**: window size and hop, complete windows only.
- **Streaming windows**: `StreamWindow<Size>` takes one sample at a time and reports when a window is ready. Its sample storage is fixed at compile time.
- **`FixedBuffer<T, N>`**: a fixed-capacity ring buffer with no heap allocation. It overwrites the oldest value when full.

## Layout

```
sensor-lib/
├── sample.hpp        # struct Sample
├── loader.hpp        # load_csv()
├── stats.hpp         # Stats, compute_stats()
├── window.hpp        # make_windows()
├── fixed-buffer.hpp  # FixedBuffer<T, N>
├── stream.hpp        # StreamWindow<Size>
└── main.cpp          # command-line demo
```

## Input format

A CSV file with a header row, as written by `sensor-receiver`:

```
timestamp_ms,ax,ay,az,gx,gy,gz
```

All values are integers. A row with a non-numeric field or the wrong number of fields is skipped and counted.

## Build and run

```
clang++ -std=c++17 -Wall -Wextra -g -fsanitize=address,undefined main.cpp -o sensor-tool
./sensor-tool recording.csv
```

For speed, build without the sanitizers and with `-O2`.

## Example output

On a real 31.9 s recording from the STM32 board (100 Hz, 200-sample windows, hop 100):

```
samples: 3185
skipped: 0
first t=103310 last t=135150
  ax min -1000 max 990 mean -6.11 std 578.47
  ay min 0 max 0 mean 0.00 std 0.00
  az min 980 max 980 mean 980.00 std 0.00
  gx min 0 max 0 mean 0.00 std 0.00
  gy min 0 max 0 mean 0.00 std 0.00
  gz min 0 max 0 mean 0.00 std 0.00
windows: 30
  window 0 t=103310 ax mean -5.00 std 577.34
  window 1 t=104310 ax mean -5.00 std 577.34
  window 2 t=105310 ax mean -5.00 std 577.34
  stream window 0 t=103310 ax mean -5.00 std 577.34
  stream window 1 t=104310 ax mean -5.00 std 577.34
  stream window 2 t=105310 ax mean -5.00 std 577.34
stream windows: 30
```

## Using the library

```cpp
#include "loader.hpp"
#include "stats.hpp"
#include "stream.hpp"
#include "window.hpp"

LoadResult r = load_csv("recording.csv");
if (!r.opened) { /* could not open the file */ }
// r.samples is a std::vector<Sample>, r.skipped counts bad rows

// statistics for the whole recording
auto stats = compute_stats(r.samples);
double mean = stats["ax"].mean();
double std  = stats["ax"].stddev();

// batch windows: size 200, hop 100
for (const Window& w : make_windows(r.samples.size(), 200, 100)) {
    auto first = r.samples.begin() + w.start;
    auto ws = compute_stats(first, first + w.size);
}

// streaming windows: one sample at a time
StreamWindow<200> sw(100);
for (const auto& s : r.samples) {
    if (sw.push(s)) {
        auto ws = sw.stats();   // statistics of the latest 200 samples
    }
}
```

## How it was checked

| Check | Result |
|---|---|
| Sample count and timestamps against `log-analyzer.sh` | 3185 samples, `t` from 103310 to 135150 (31.84 s) |
| Min, max and mean per channel against `log-analyzer.sh` | Identical on every channel |
| Window count, size 200 and hop 100 | 30, as (3185 − 200) / 100 + 1 predicts |
| Streaming against batch windows | Same start time, mean and std for the windows compared; the counts agree at hop 100 (30) and hop 50 (60) |
| Copy of the recording with two corrupted rows | 3183 samples, 2 skipped |
| Size of `StreamWindow<200>` | 3232 bytes |
| Build with `-fsanitize=address,undefined` | No reports in normal use |

## Design notes

- **Header-only.** Functions are `inline` and every header has `#pragma once`, so any file can include them without duplicate-definition errors.
- **Result struct, not printing.** `load_csv` returns a `LoadResult` (samples, skipped count, whether the file opened). The caller decides what to print.
- **Integer sizes.** `sum` is a `long` because an `int` sum overflows after about 11 minutes at the largest `short` value, and about 6 hours at 1 g. `sum_sq` is a `long long` because a single square can reach about 1.07 billion.
- **Standard deviation** is the population version: the mean of the squares minus the square of the mean.
- **Streaming matches batch.** A window is ready when the buffer holds `Size` samples and the count since the first window is a multiple of `hop`. That is exactly where the batch windows end.
- **Guard on `hop`.** A hop of 0 is treated as 1. Without it, the 200th sample divides by zero and the program dies with `SIGFPE`.
- **Why the windows above are identical.** The generated test signal on `ax` repeats every 200 samples, the same as the window size. Real motion data will not behave like this.

## Limitations

- Fixed to the six IMU channels and the seven-column CSV format.
- Only complete windows are produced. A partial window at the end of a recording is dropped.
- `StreamWindow::stats()` builds a `std::map`, which allocates on the heap. The sample storage is fixed-size, but the statistics path is not heap-free yet. A `std::array<Stats, 6>` would fix that.
- No automated test suite and no build script yet. The checks above were done by hand against the shell script and the Python tools.
- Tested only on the generated test signal. The board had no IMU fitted at the time, so there are no real activity recordings yet.
