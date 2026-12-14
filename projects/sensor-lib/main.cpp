#include <iostream>
#include <iomanip>

#include "loader.hpp"
#include "stats.hpp"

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
    return 0;
}