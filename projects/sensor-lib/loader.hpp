#pragma once

#include <exception>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "sample.hpp"

struct LoadResult {
    std::vector<Sample> samples;
    int skipped = 0;
    bool opened = true;
};

inline LoadResult load_csv(const std::string& path) {
    LoadResult result;
    std::ifstream in(path);
    if (!in) {
        result.opened = false;
        return result;
    }

    std::string line;
    std::getline(in, line);                          // skip the header

    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string field;
        std::vector<int> v;
        try {
            while (std::getline(ss, field, ',')) v.push_back(std::stoi(field));
        } catch (const std::exception&) {
            result.skipped++;
            continue;
        }

        if (v.size() != 7) {
            result.skipped++;
            continue;
        }
        result.samples.push_back({static_cast<unsigned int>(v[0]),
                                  static_cast<short>(v[1]), static_cast<short>(v[2]),
                                  static_cast<short>(v[3]), static_cast<short>(v[4]),
                                  static_cast<short>(v[5]), static_cast<short>(v[6])});
    }
    return result;
}