#include <array>
#include <cstddef>
#include <iostream>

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
    std::cout << clamp_to(15, 0, 10) << "\n";
    std::cout << clamp_to(-2.5, -1.0, 1.0) << "\n";

    FixedBuffer<int, 3> a;
    for (int i = 1; i <= 4; i++)
        std::cout << "push " << i << ": " << (a.push(i) ? "ok" : "full") << "\n";
    int x = 0;
    while (a.pop(x)) std::cout << "pop " << x << "\n";

    FixedBuffer<Sample, 2> b;
    b.push({0, 120, 0, 980});
    b.push({10, -300, 5, 981});
    Sample s{};
    b.pop(s);
    std::cout << "first t=" << s.t << " size " << b.size()
              << " cap " << FixedBuffer<Sample, 2>::capacity() << "\n";
    return 0;
}