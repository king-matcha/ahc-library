#pragma once
#include <cstdint>

namespace ahc {
// Integer half-open rectangle [l, r) x [t, b). Touching edges are disjoint.
struct Rect {
    std::int32_t l, t, r, b;

    constexpr bool valid() const { return l < r && t < b; }
    constexpr std::uint64_t area() const {
        if (!valid()) return 0;
        auto w = static_cast<std::uint64_t>(std::int64_t{r} - l);
        auto h = static_cast<std::uint64_t>(std::int64_t{b} - t);
        return w * h;
    }
    constexpr bool contains(int x, int y) const {
        return l <= x && x < r && t <= y && y < b;
    }
    constexpr bool overlaps(Rect q) const {
        return valid() && q.valid() && l < q.r && q.l < r && t < q.b && q.t < b;
    }
};
}  // namespace ahc
