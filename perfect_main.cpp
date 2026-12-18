#include <cstdlib>
#include <cstdio>

#include "perfect.hpp"

int main(){
    showNPerfect(8);
    showPerfectWithinBound(8, 2000);

    char* strings[8];
    size_t w = storeNPerfectAsString(8, strings);
    for(size_t i = 0; i < w; i++){
        printf("Perfect %zu = %s\n", i+1, strings[i]);
        free(strings[i]);
    }

    return 0;
}