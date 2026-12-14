#pragma once

#include <cstddef>
#include <vector>

struct Window {
    std::size_t start;   // index of the first sample
    std::size_t size;    // number of samples
};

inline std::vector<Window> make_windows(std::size_t n, std::size_t size, std::size_t hop) {
    std::vector<Window> out;
    if (size == 0 || hop == 0 || n < size) return out;
    for (std::size_t start = 0; start + size <= n; start += hop)
        out.push_back({start, size});
    return out;
}