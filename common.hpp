#pragma once
#include<cstdint>
// This very slow for large integers. 
// A more efficient algorithm like Miller-Rabin might be preferable.
bool isPrime(uint64_t candidate);