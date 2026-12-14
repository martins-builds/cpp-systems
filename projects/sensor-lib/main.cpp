#include <iostream>
#include <iomanip>

#include "loader.hpp"
#include "stats.hpp"
#include "window.hpp"
#include "stream.hpp"

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "usage: " << argv[0] << " <recording.csv>\n";
        return 1;
    }
    LoadResult r = load_csv(argv[1]);
    if (!r.opened) {
        std::cerr << "error: cannot open " << argv[1] << "\n";
        return 1;
    }
    if (r.samples.empty()) {
        std::cerr << "error: no samples\n";
        return 1;
    }
    std::cout << "samples: " << r.samples.size() << "\n";
    std::cout << "skipped: " << r.skipped << "\n";
    std::cout << "first t=" << r.samples.front().t
              << " last t=" << r.samples.back().t << "\n";

    auto stats = compute_stats(r.samples);
    std::cout << std::fixed << std::setprecision(2);
    for (const auto& [name, st] : stats)
        std::cout << "  " << name << " min " << st.min << " max " << st.max
                  << " mean " << st.mean() << " std " << st.stddev() << "\n";
    
    auto windows = make_windows(r.samples.size(), 200, 100);   // 2 s windows, 50% overlap
    std::cout << "windows: " << windows.size() << "\n";
    for (std::size_t i = 0; i < windows.size() && i < 3; i++) {
        const Window& w = windows[i];
        auto first = r.samples.begin() + w.start;
        auto ws = compute_stats(first, first + w.size);
        std::cout << "  window " << i << " t=" << r.samples[w.start].t
                  << " ax mean " << ws["ax"].mean()
                  << " std " << ws["ax"].stddev() << "\n";
    }
    StreamWindow<200> sw(100);
    int ready = 0;
    for (const auto& s : r.samples) {
        if (sw.push(s)) {
            if (ready < 3) {
                auto ws = sw.stats();
                std::cout << "  stream window " << ready << " t=" << sw.start_time()
                          << " ax mean " << ws["ax"].mean()
                          << " std " << ws["ax"].stddev() << "\n";
            }
            ++ready;
        }
    }
    std::cout << "stream windows: " << ready << "\n";

    StreamWindow<200> sw2(50);
    int ready2 = 0;
    for (const auto& s : r.samples)
        if (sw2.push(s)) ++ready2;
    std::cout << "hop 50: stream " << ready2
              << " batch " << make_windows(r.samples.size(), 200, 50).size() << "\n";

    StreamWindow<200> sw3(0);
    for (int i = 0; i < 200; i++) sw3.push(r.samples[i]);
    std::cout << "survived\n";
    return 0;
}