#include "../include/ahc/annealing.hpp"
#include "../include/ahc/timer.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>

int main() {
    // Toy minimization with two local minima. Preserve the best visited state.
    auto cost = [](int x) { return std::min(std::abs(x + 7) + 4, std::abs(x - 5)); };
    ahc::Timer timer;
    ahc::Rng rng(42);
    int x = -7, best = x;
    constexpr int steps = 10000;
    for (int i = 0; i < steps; ++i) {
        int next = x + (rng.index(2) ? 1 : -1);
        double temp = ahc::geometric_temperature(8, 0.05, double(i) / (steps - 1));
        if (ahc::accept_gain(cost(x) - cost(next), temp, rng)) x = next;
        if (cost(x) < cost(best)) best = x;
    }
    std::cout << best << ' ' << cost(best) << '\n';
    std::cerr << timer.ms() << " ms\n";
}
