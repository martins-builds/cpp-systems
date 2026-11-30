#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
#include <cstdlib>

struct Sample {
    unsigned int t;
    short ax, ay, az;
};

double mean(const std::vector<Sample>& v) {
    if (v.empty()) return 0.0;
    double sum = std::accumulate(v.begin(), v.end(), 0.0,
        [](double acc, const Sample& s) { return acc + s.ay; });
    return sum / v.size();
}

int main() {
    std::vector<Sample> data{
        {0, 120, 0, 980}, {10, -300, 5, 981}, {20, 990, 0, 980},
        {30, -1000, 0, 979}, {40, 50, 3, 980}, {50, 700, 0, 980},
    };

    // min / max / mean of ax
    auto mm = std::minmax_element(data.begin(), data.end(),
        [](const Sample& a, const Sample& b) { return a.ax < b.ax; });
    long sum = std::accumulate(data.begin(), data.end(), 0,
        [](long acc, const Sample& s) { return acc + s.ax; });
    std::cout << "ax min " << mm.first->ax << " max " << mm.second->ax
              << " mean " << static_cast<double>(sum) / data.size() << "\n";

    // how many samples have |ax| > 500
    auto n = std::count_if(data.begin(), data.end(),
        [](const Sample& s) { return std::abs(s.ax) > 500; });
    std::cout << "big: " << n << "\n";

    // first sample where az is not exactly 980
    auto it = std::find_if(data.begin(), data.end(),
        [](const Sample& s) { return s.az != 980; });
    if (it != data.end()) std::cout << "first odd az at t=" << it->t << "\n";

    // sort by ax, descending
    std::sort(data.begin(), data.end(),
        [](const Sample& a, const Sample& b) { return a.ax > b.ax; });
    for (const auto& s : data) std::cout << s.t << ":" << s.ax << " ";
    std::cout << "\n";

    std::cout << "mean ay " << mean(data) << "\n";

    auto none = std::find_if(data.begin(), data.end(),
        [](const Sample& s) { return s.ax > 5000; });

    if (none != data.end()) std::cout << "t=" << none->t << "\n";
    else std::cout << "not found\n";

    std::cout << "before " << data.size() << "\n";
    data.erase(std::remove_if(data.begin(), data.end(),
        [](const Sample& s) { return s.az != 980; }),
    data.end());
    std::cout << "after " << data.size() << "\n";

    for (const auto& s : data) std::cout << s.t << " ";
    std::cout << "\n";
}