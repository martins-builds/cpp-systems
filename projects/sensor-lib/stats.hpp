#pragma once

#include <map>
#include <string>
#include <vector>
#include <cmath>

#include "sample.hpp"

struct Stats {
    int min = 0, max = 0;
    long sum = 0;
    long long sum_sq = 0;
    int n = 0;

    void add(int v) {
        if (n == 0) min = max = v;
        if (v < min) min = v;
        if (v > max) max = v;
        sum += v;
        sum_sq += static_cast<long long>(v) * v;
        n++;
    }

    double mean() const {
        return n == 0 ? 0.0 : static_cast<double>(sum) / n;
    }

    double stddev() const {
    if (n == 0) return 0.0;
    double m = mean();
    double var = static_cast<double>(sum_sq) / n - m * m;
    return var > 0.0 ? std::sqrt(var) : 0.0;
}
};

inline std::map<std::string, Stats> compute_stats(const std::vector<Sample>& data) {
    std::map<std::string, Stats> stats;
    for (const auto& s : data) {
        stats["ax"].add(s.ax);
        stats["ay"].add(s.ay);
        stats["az"].add(s.az);
        stats["gx"].add(s.gx);
        stats["gy"].add(s.gy);
        stats["gz"].add(s.gz);
    }
    return stats;
}