//https://projecteuler.net/problem=266
//Pseudo Square Root

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#define N 190
#define PRIMES 21
#define SUBSETS 2097162
#define u128 __uint128_t

typedef struct {
    uint64_t values[4];
} u256;


int isPrime(int n) {
    if (n < 2) return 0;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0) return 0;
    return 1;
}

u256 multiplySmall(u256 a, int m) {
    u256 result = {{0, 0, 0, 0}};
    u128 carry = 0;
    for (int i = 0; i < 4; i++) {
        u128 cur = (u128)a.values[i] * m + carry;
        result.values[i] = (uint64_t)cur;
        carry = cur >> 64;
    }

    return result;
}

u256 square128(u128 x) {
    u256 result = {{0, 0, 0, 0}};
    uint64_t xvalues[2] = {
        (uint64_t)x,
        (uint64_t)(x >> 64)
    };

    for (int i = 0; i < 2; i++) {
        u128 carry = 0;
        for (int j = 0; j < 2; j++) {
            int k = i + j;

            u128 cur = (u128)xvalues[i] * xvalues[j] + result.values[k] + carry;
            result.values[k] = (uint64_t)cur;
            carry = cur >> 64;
        }
        int k = i + 2;
        while (carry != 0 && k < 4) {
            u128 cur = (u128)result.values[k] + carry;
            result.values[k] = (uint64_t)cur;
            carry = cur >> 64;
            k++;
        }
    }
    return result;
}

int cmp256(u256 a, u256 b) {
    for (int i = 3; i >= 0; i--) {
        if (a.values[i] > b.values[i]) return 1;
        if (a.values[i] < b.values[i]) return -1;
    }
    return 0;
}

u128 integerSqrt(u256 n) {
    u128 low = 0;
    u128 high = -1;

    while (high - low > 1) {
        u128 mid = low + (high - low) / 2;
        if (cmp256(square128(mid), n) <= 0) low = mid;
        else high = mid;
    }

    return low;
}

int cmp128(const void *a, const void *b) {
    u128 x = *(const u128*)a;
    u128 y = *(const u128*)b;
    return (x > y) - (x < y);
}

void fillFactors(int arr[], u128 *factors) {
    for (int i = 0; i < SUBSETS; i++) {
        u128 factor = 1;
        for (int j = 0; j < PRIMES; j++) {
            if (i & (1 << j)) factor *= (u128)arr[j];
        }
        factors[i] = factor;
    }

    qsort(factors, SUBSETS, sizeof(u128), cmp128);
}

void printAnswer(u128 x) {
    long mod = 10000000000000000;
    long ans = x % mod;
    printf("%ld\n", ans);
}


int main(void) {
    int a[PRIMES] = {0};
    int b[PRIMES] = {0};
    int alen = 0;
    int blen = 0;
    u256 p = {{1, 0, 0, 0}};
    for (int i = 2; i < N; i++) {
        if (!isPrime(i)) continue;
        p = multiplySmall(p, i);
        if ((alen+blen) % 2 == 0) a[alen++] = i;
        else b[blen++] = i;
    }

    u128 *af = malloc(sizeof(u128) * SUBSETS);
    u128 *bf = malloc(sizeof(u128) * SUBSETS);

    fillFactors(a, af);
    fillFactors(b, bf);

    u128 root = integerSqrt(p);
    u128 max = 0;
    int j = (int)SUBSETS - 1;
    for (int i = 0; i < SUBSETS; i++) {
        while (j >= 0 && af[i] > root / bf[j]) j--;
        if (j < 0) break;
        u128 val = af[i] * bf[j];
        if (val > max) max = val;
    }
    printAnswer(max);

    free(af);
    free(bf);
    return 0;
}