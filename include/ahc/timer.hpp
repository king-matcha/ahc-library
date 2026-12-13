#pragma once
#include <algorithm>
#include <chrono>

namespace ahc {
class Timer {
    using Clock = std::chrono::steady_clock;
    Clock::time_point start_ = Clock::now();
public:
    void reset() { start_ = Clock::now(); }
    double ms() const {
        return std::chrono::duration<double, std::milli>(Clock::now() - start_).count();
    }
    double progress(double budget_ms) const {
        return budget_ms > 0 ? std::clamp(ms() / budget_ms, 0.0, 1.0) : 1.0;
    }
};
}  // namespace ahc
