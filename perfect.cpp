// Type your code here, or load an example.

#include<cstdlib>
#include<cstring>
#include<cstdio>
#include<cstdint>
#include<cmath>
#include<cassert>

#include "common.hpp"
#include "perfect.hpp"

uint64_t perfectAt(uint64_t prime) {
    if(prime < 2 || prime > 32) return 0;
    // 2^(index-1) * (2^p - 1)
    auto r =  uint64_t{1} << (prime-1); // pow(2, prime-1);
    auto l =  (uint64_t{1} << prime) - 1; //pow(2, prime) - 1;
    if(isPrime(l)) return r * l;

    return 0;
}

// 9. Функция, която запазва в масив първите n на брой съвършени числа като се
// използва връзката на перфектните числа с простите Мерсенови числа
size_t storeNPerfect(uint64_t input, uint64_t out[8]){
    auto bound = 32u;
    size_t index = 0;
    if(input > 8) return 0;

    memset(out, 0, 8*sizeof(*out));

    for(uint64_t i = 2; i < bound; i++) {
        if(i > 2 && i % 2 == 0) continue;
        if(input == 0) break;
        if(isPrime(i)) {
            auto next = perfectAt(i);
            if(next == 0) continue;
            input--;
            out[index++] = next;
        }
    }
    return index;
}


// 10. Функция, която запазва в масив от тип символен низ представянето във вида
// 2𝑝−1. (2𝑝 − 1) на първите n на брой съвършени числа , n <= 8. Необходимо е да се
// използва връзката на перфектните числа с простите Мерсенови числа. Символният
// низ трябва да изглежда по следния начин: 2^(5-1).(2^5-1)
size_t storeNPerfectAsString(uint64_t input, char* strings[8]){
    auto bound = 32u;
    size_t index = 0;
    if(input > 8) return 0;

    for(uint64_t i = 2; i < bound; i++) {
        if(i > 2 && i % 2 == 0) continue;
        if(input == 0) break;
        if(isPrime(i)) {
            auto next = perfectAt(i);
            if(next == 0) continue;
            input--;

            auto size = snprintf(nullptr, 0, "2^(%llu-1).(2^%llu-1)", i, i); 
            auto buffer = (char*) malloc(size+1);
            assert(buffer != nullptr);
            auto w = snprintf(buffer, size+1, "2^(%llu-1).(2^%llu-1)", i, i);
            assert(w == size);
            strings[index++] = buffer;
        }
    }
    return index;
}

// 7. Функция, която показва първите n на брой съвършени числа.
void showNPerfect(uint64_t input){
    uint64_t nums[8];

    auto written = storeNPerfect(input, nums);

    for(uint64_t i = 0; i < written; i++) {
        printf("Perfect: %llu\n", nums[i]);
    }
}

// 8. Функция, която запазва в масив всички намерени съвършени числа в даден
// интервал.
size_t storePerfectWithinBound(uint64_t a, uint64_t b, uint64_t out[8]){
    auto bound = 32u;
    size_t index = 0;

    memset(out, 0, 8*sizeof(*out));

    for(uint64_t i = 2; i < bound; i++) {
        if(i > 2 && i % 2 == 0) continue;
        if(isPrime(i)) {
            auto next = perfectAt(i);
            if(next == 0) continue;
            if(next < a) continue;
            if(next > b) break;
            out[index++] = next;
        }
    }

    return index;
}

size_t storePerfectWithinBoundAsString(uint64_t a, uint64_t b, char* strings[8]) {
    auto bound = 32u;
    size_t index = 0;

    for(uint64_t i = 2; i < bound; i++) {
        if(i > 2 && i % 2 == 0) continue;
        if(isPrime(i)) {
            auto next = perfectAt(i);
            if(next == 0) continue;
            if(next < a) continue;
            if(next > b) break;

            auto size = snprintf(nullptr, 0, "2^(%llu-1).(2^%llu-1)", i, i); 
            auto buffer = (char*) malloc(size+1);
            assert(buffer != nullptr);
            auto w = snprintf(buffer, size+1, "2^(%llu-1).(2^%llu-1)", i, i);
            assert(w == size);
            strings[index++] = buffer;
        }
    }

    return index;
}

// 6. Функция, която показва всички съвършени числа в даден интервал.
void showPerfectWithinBound(uint64_t a, uint64_t b) {
    uint64_t nums[8];
    auto written = storePerfectWithinBound(a, b, nums);

    for(uint64_t i = 0; i < written; i++) {
        printf("Perfect in range: %llu\n", nums[i]);
    }
}