#include "lib.h"
#include <stdlib.h>

int prime_count(int a, int b) {
    if (b < 2) {
        return 0;
    }
    if (a < 2) {
        a = 2;
    }    

    int size = b + 1;
    char *is_prime = (char*)malloc(size * sizeof(char));
    if (!is_prime) {
        return -1;
    }

    for (int i = 0; i < size; i++) {
        is_prime[i] = 1;
    }
    is_prime[0] = 0;
    is_prime[1] = 0;

    for (int p = 2; p * p <= b; p++) {
        if (is_prime[p]) {
            for (int i = p * p; i <= b; i += p) {
                is_prime[i] = 0;
            }
        }
    }

    int count = 0;
    for (int i = a; i <= b; i++) {
        if (is_prime[i]) {
            ++count;
        }
    }
    free(is_prime);
    return count;
}


float e(int x) {
    if (x == 0) return 1.0f;
    float sum = 1.0f;
    float term = 1.0f;
    
    for (int n = 1; n <= x; n++) {
        term /= n;
        sum += term;
    }
    return sum;
}