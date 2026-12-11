#ifndef RTWEEKEND_H
#define RTWEEKEND_H

#include <chrono>
#include <cmath>
#include <limits>
#include <memory>
#include <random>
#include <thread>

// Usings
using std::make_shared;
using std::shared_ptr;
using std::sqrt;

// Constants
const double infinity = std::numeric_limits<double>::infinity();
const double pi = 3.1415926535897932385;

// Utility Functions
inline double degrees_to_radians(double degrees)
{
    return degrees * pi / 180.0;
}

// Thread-local RNG. rand() is not thread-safe and was being called
// concurrently from every render thread (undefined behavior, plus one
// shared sequence partitioned arbitrarily across threads); srand() was
// also never called, so every run repeated the same sequence. Each
// thread now gets its own std::mt19937, seeded from random_device
// mixed with the thread id and the clock so threads and runs differ.
inline std::mt19937 &thread_local_rng()
{
    thread_local std::mt19937 rng = [] {
        std::random_device rd;
        auto ticks = std::chrono::high_resolution_clock::now().time_since_epoch().count();
        std::seed_seq seed{
            rd(), rd(), rd(), rd(),
            static_cast<unsigned>(std::hash<std::thread::id>{}(std::this_thread::get_id())),
            static_cast<unsigned>(ticks & 0xFFFFFFFFULL),
            static_cast<unsigned>((ticks >> 32) & 0xFFFFFFFFULL)};
        return std::mt19937(seed);
    }();
    return rng;
}

inline double random_double()
{
    // Returns a random real in [0,1).
    std::uniform_real_distribution<double> distribution(0.0, 1.0);
    return distribution(thread_local_rng());
}

inline double random_double(double min, double max)
{
    // Returns a random real in [min,max).
    return min + (max - min) * random_double();
}

inline double clamp(double x, double min, double max)
{
    if (x < min)
        return min;
    if (x > max)
        return max;
    return x;
}

// Common Headers
#include "ray.h"
#include "vec3.h"

#endif