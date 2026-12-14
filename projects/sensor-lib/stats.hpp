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

inline void add_sample(std::map<std::string, Stats>& stats, const Sample& s) {
    stats["ax"].add(s.ax);
    stats["ay"].add(s.ay);
    stats["az"].add(s.az);
    stats["gx"].add(s.gx);
    stats["gy"].add(s.gy);
    stats["gz"].add(s.gz);
}

template <typename It>
std::map<std::string, Stats> compute_stats(It first, It last) {
    std::map<std::string, Stats> stats;
    for (It it = first; it != last; ++it) add_sample(stats, *it);
    return stats;
}

template <typename It>
std::map<std::string, Stats> compute_stats(It first, It last) {
    std::map<std::string, Stats> stats;
    for (It it = first; it != last; ++it) {
        stats["ax"].add(it->ax);
        stats["ay"].add(it->ay);
        stats["az"].add(it->az);
        stats["gx"].add(it->gx);
        stats["gy"].add(it->gy);
        stats["gz"].add(it->gz);
    }
    return stats;
}

inline std::map<std::string, Stats> compute_stats(const std::vector<Sample>& data) {
    return compute_stats(data.begin(), data.end());
}