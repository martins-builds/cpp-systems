#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Sample { unsigned int t; short ax, ay, az; };

// one function updates a Stats for one new value
void add(Stats& s, int v) {
    if (s.n == 0) s.min = s.max = v;
    if (v < s.min) s.min = v;
    if (v > s.max) s.max = v;
    s.sum += v;
    s.n++;
}

struct Stats {
    int min = 0, max = 0;
    long sum = 0;
    int n = 0;
};

int main() {
    // counting labels
    std::vector<std::string> labels{"walk", "sit", "walk", "run", "sit", "walk"};
    std::map<std::string, int> counts;
    for (const auto& l : labels) counts[l]++;

    for (const auto& [name, n] : counts)
        std::cout << name << ": " << n << "\n";

    // safe lookup
    auto it = counts.find("jump");
    if (it == counts.end()) std::cout << "jump: none\n";
    std::cout << "size " << counts.size() << "\n";

    // per-channel stats
    int ax_vals[] = {120, -300, 990};
    std::map<std::string, Stats> stats;
    for (int v : ax_vals) {
        Stats& s = stats["ax"];          // inserts a default Stats the first time
        if (s.n == 0) s.min = s.max = v;
        if (v < s.min) s.min = v;
        if (v > s.max) s.max = v;
        s.sum += v;
        s.n++;
    }
    for (const auto& [name, s] : stats)
        std::cout << name << " min " << s.min << " max " << s.max
                  << " mean " << static_cast<double>(s.sum) / s.n << "\n";
    return 0;
}