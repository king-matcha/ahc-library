#include "../include/ahc/random.hpp"
#include "../include/ahc/annealing.hpp"
#include "../include/ahc/rect.hpp"
#include "../include/ahc/timer.hpp"
#include <cassert>
#include <cmath>
#include <stdexcept>

int main() {
    constexpr ahc::Rect a{0, 0, 4, 3};
    static_assert(a.area() == 12 && a.contains(0, 0) && !a.contains(4, 2));
    static_assert(!a.overlaps({4, 0, 5, 1}) && a.overlaps({3, 2, 5, 4}));
    static_assert(!a.overlaps({1, 1, 1, 2}));
    static_assert(ahc::Rect{-100000, -100000, 100000, 100000}.area() == 40000000000ULL);
    ahc::Rng x(17), y(17);
    for (int i = 0; i < 10000; ++i) {
        double u = x.unit();
        assert(0 <= u && u < 1 && u == y.unit());
        int j = x.index(7);
        assert(0 <= j && j < 7 && j == y.index(7));
    }
    try { x.index(0); assert(false); } catch (const std::invalid_argument&) {}
    assert(ahc::accept_gain(1, 0, x) && !ahc::accept_gain(-1, 0, x));
    assert(std::abs(ahc::geometric_temperature(100, 1, .5) - 10) < 1e-9);
    assert(ahc::geometric_temperature(1, .01, 1) == .01);
    ahc::Timer t;
    assert(t.ms() >= 0 && t.progress(0) == 1);
}
