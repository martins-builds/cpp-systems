#pragma once

#include <array>
#include <cstddef>

template <typename T, std::size_t N>
class FixedBuffer {
    static_assert(N > 0, "capacity must be positive");
public:
    // when full, overwrites the oldest value
    void push(const T& v) {
        if (count_ == N) {
            data_[head_] = v;
            head_ = (head_ + 1) % N;
            return;
        }
        data_[(head_ + count_) % N] = v;
        ++count_;
    }

    bool pop(T& out) {
        if (count_ == 0) return false;
        out = data_[head_];
        head_ = (head_ + 1) % N;
        --count_;
        return true;
    }

    // i = 0 is the oldest stored value
    const T& operator[](std::size_t i) const { return data_[(head_ + i) % N]; }

    std::size_t size() const { return count_; }
    bool full() const { return count_ == N; }
    static constexpr std::size_t capacity() { return N; }

private:
    std::array<T, N> data_{};
    std::size_t head_ = 0;
    std::size_t count_ = 0;
};