#pragma once

#include <cstddef>
#include <map>
#include <string>

#include "fixed-buffer.hpp"
#include "sample.hpp"
#include "stats.hpp"

template <std::size_t Size>
class StreamWindow {
public:
    explicit StreamWindow(std::size_t hop) : hop_((hop == 0 ? 1 : hop)) {}

    // feed one sample; returns true when a full window is ready
    bool push(const Sample& s) {
        buf_.push(s);
        ++count_;
        return count_ >= Size && (count_ - Size) % hop_ == 0;
    }

    std::map<std::string, Stats> stats() const {
        std::map<std::string, Stats> out;
        for (std::size_t i = 0; i < buf_.size(); ++i) add_sample(out, buf_[i]);
        return out;
    }

    unsigned int start_time() const { return buf_[0].t; }

private:
    FixedBuffer<Sample, Size> buf_;
    std::size_t hop_;
    std::size_t count_ = 0;
};