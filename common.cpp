#include "common.hpp"

// This very slow for large integers. 
// A more efficient algorithm like Miller-Rabin might be preferable.
bool isPrime(uint64_t candidate) {
    if (candidate < 2) return false;
    if (candidate == 2) return true;
    if (candidate % 2 == 0) return false;

    for (uint64_t i = 3; i <= candidate / i; i += 2) {
        if (candidate % i == 0) return false;
    }

    return true;
}