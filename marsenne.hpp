#pragma once
#include <cstdint>
#include "segmented_list.hpp"

// 1. Функция, която проверява дали едно число е число на Мерсен
bool isMersenne(uint64_t candidate);

// 2. Функция, която проверява дали едно число на Мерсен е просто.
bool isMersennePrime(uint64_t candidate);

// 3. Функция, която показва всички делители на дадено число, с изключение на
// единицата и самото число.
void showDivisors(uint64_t n);

// 4. Функция, която записва в масив всички прости делители на едно число.
size_t storePrimeDivisors(uint64_t n, uint64_t divisors[15]);

struct Slice {
    uint64_t* value;
    size_t len;
};

// 5. Функция, която записва в масив разликата на множествата от съставни делители на
// две числа.
Slice setDifferenceOfCompositeDivisors(uint64_t a, uint64_t b);