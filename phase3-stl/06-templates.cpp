#include <array>
#include <cstddef>
#include <iostream>
#include <cassert>

struct Sample { unsigned int t; short ax, ay, az; };

template <typename T>
T clamp_to(const T& v, const T& lo, const T& hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

template <typename T, std::size_t N>
class FixedBuffer {
    static_assert(N > 0, "capacity must be positive");
public:
    bool push(const T& v) {
    if (count_ == N) {
        data_[head_] = v;
        head_ = (head_ + 1) % N;
        return true;
    }
    data_[(head_ + count_) % N] = v;
    ++count_;
    return true;
}
    bool pop(T& out) {
        if (count_ == 0) return false;              // empty
        out = data_[head_];
        head_ = (head_ + 1) % N;
        --count_;
        return true;
    }
    std::size_t size() const { return count_; }
    static constexpr std::size_t capacity() { return N; }
private:
    std::array<T, N> data_{};
    std::size_t head_ = 0;
    std::size_t count_ = 0;
};

int main() {
    FixedBuffer<int, 5> buf;
    int next_in = 0, next_out = 0;
    for (int round = 0; round < 1000; round++) {
        for (int i = 0; i < 3; i++) buf.push(next_in++);
        for (int i = 0; i < 3; i++) {
            int v = -1;
            bool ok = buf.pop(v);
            assert(ok);                  // the buffer must not be empty
            assert(v == next_out);       // values must come out in order
            next_out++;
        }
    }
    assert(buf.size() == 0);
    std::cout << "wraparound test passed\n";
    return 0;
}