#include<cstdlib>
#include<cstring>
#include<cstdio>
#include<cstdint>
#include<cmath>
#include<cassert>
#include<algorithm>

#include "common.hpp"
#include "marsenne.hpp"
#include "segmented_list.hpp"

#if __cplusplus >= 202002L 
#include <bit>
uint8_t ctz(uint64_t n){
    return std::countr_zero(n);
}
#else
uint8_t ctz(uint64_t n){
    return n == 0 ? 64 : __builtin_ctzll(n);
}
#endif

// 1. Функция, която проверява дали едно число е число на Мерсен
bool isMersenne(uint64_t candidate) {
    return candidate != 0 && (candidate & (candidate + 1)) == 0;
}

// 2. Функция, която проверява дали едно число на Мерсен е просто.
bool isMersennePrime(uint64_t candidate) {
    return isMersenne(candidate) && isPrime(ctz(candidate+1)) && isPrime(candidate);
}

// 3. Функция, която показва всички делители на дадено число, с изключение на
// единицата и самото число.
void showDivisors(uint64_t n) {
    printf("Divisors of %llu:", n);
    for(uint64_t i = 2; i < n; i++){
        if(n % i == 0) printf(" %llu", i);
    }
    printf("\n");
}

// 4. Функция, която записва в масив всички прости делители на едно число.
size_t storePrimeDivisors(uint64_t n, uint64_t divisors[15]) {
    size_t index = 0;
    for(uint64_t i = 2; i <= n; i++){
        if(n % i == 0 && isPrime(i)) {
            divisors[index++] = i;
        }
        if (i == n) break;
    }

    return index;
}


// 5. Функция, която записва в масив разликата на множествата от съставни делители на
// две числа.
bool setDifferenceOfCompositeDivisorsInternal(uint64_t a, uint64_t b, Block* out){
    auto m = std::max(a,b);

    for(uint64_t i = 4; i <= m; i++) {
        if(((a % i == 0) != (b % i == 0)) && !isPrime(i)){
            if(!append(out, i)) return false;
        }
        if (i == m) break;
    }

    return true;
}

Slice setDifferenceOfCompositeDivisors(uint64_t a, uint64_t b){
    Block* head = newBlock();
    if(head == nullptr) return {nullptr,0};
    auto success = setDifferenceOfCompositeDivisorsInternal(a, b, head);
    if(!success) {
        freeBlock(head);
        return {nullptr,0};
    };

    auto len = blockLen(head);

    if (len == 0) {
        freeBlock(head);
        return {nullptr, 0};
    }

    uint64_t* nums = (uint64_t*) malloc(len * sizeof(uint64_t));

    if (nums == nullptr) {
        freeBlock(head);
        return {nullptr, 0};
    }

    size_t j = 0;
    Block* next = head;
    while(next != nullptr) {
        memcpy(nums + j, next->values, next->len * sizeof(uint64_t));

        j += next->len;
        next = next->next;
    }
    freeBlock(head);
    return {nums, j};
}