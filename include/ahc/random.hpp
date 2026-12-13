#pragma once
#include <cstdint>
#include <random>
#include <stdexcept>

namespace ahc {
class Rng {
    std::mt19937_64 engine_;
public:
    explicit Rng(std::uint64_t seed) : engine_(seed) {}
    double unit() {
        return static_cast<double>(engine_() >> 11) * 0x1.0p-53;  // [0, 1)
    }
    int index(int n) {
        if (n <= 0) throw std::invalid_argument("index needs a positive size");
        return std::uniform_int_distribution<int>(0, n - 1)(engine_);
    }
};
}  // namespace ahc
