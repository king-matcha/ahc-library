#pragma once
#include "random.hpp"
#include <cmath>
#include <stdexcept>

namespace ahc {
// Positive gain always means improvement. For minimization use old_cost - new_cost.
inline bool accept_gain(double gain, double temperature, Rng& rng) {
    if (gain >= 0.0) return true;
    return temperature > 0.0 && rng.unit() < std::exp(gain / temperature);
}

inline double geometric_temperature(double start, double end, double progress) {
    if (!(start > 0 && end > 0)) throw std::invalid_argument("temperature must be positive");
    if (progress <= 0) return start;
    if (progress >= 1) return end;
    return std::exp(std::lerp(std::log(start), std::log(end), progress));
}
}  // namespace ahc
