#include<cstdlib>
#include<cstdio>

#include "marsenne.hpp"

int main(){
    printf("%s\n", isMersenne(6) ? "true" : "false");
    printf("%s\n", isMersenne(7) ? "true" : "false");
    printf("%s\n", isMersennePrime(7) ? "true" : "false");
    showDivisors(100);
    showDivisors(69);
    showDivisors(7);
    uint64_t divs[15];
    auto written = storePrimeDivisors(7, divs);
    for(size_t i = 0; i < written; i++){
        printf("Prime divisor: %llu\n", divs[i]);
    }

    auto nums = setDifferenceOfCompositeDivisors(100, 64);

    for(size_t i = 0; i < nums.len; i++) {
        printf("Composite divisor: %llu\n", nums.value[i]);
    }
    free(nums.value);

    return 0;
}