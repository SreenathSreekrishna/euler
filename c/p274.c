//https://projecteuler.net/problem=274
//Divisibility Multipliers

#include <stdio.h>
#include <string.h>
#define MAX 10000000
#define SQRTMAX 3163

unsigned char IS_PRIME[SQRTMAX/8 + 1] = {0};
int smallPrimes[1000];
int numSmallPrimes;
long ans = 0;
int arr[MAX / 8 + 1] = {0};

int access(int i) {
    return (IS_PRIME[i/8] >> (i%8)) & 1;
}

void set(int i) {
    IS_PRIME[i/8] |= (1 << (i%8));
}

long extendedGCD(long a, long b, long *x, long *y) {
    if (b == 0) {
        *x = 1;
        *y = 0;
        return a;
    }
    long x1, y1;
    long g = extendedGCD(b, a % b, &x1, &y1);
    *x = y1;
    *y = x1 - (a / b) * y1;
    return g;
}

long modInverse(long a, long m) {
    long x, y;
    long g = extendedGCD(a, m, &x, &y);
    if (g != 1) {
        return -1;
    }
    long res = (x % m + m) % m;
    return res;
}

int accessarr(int i) {
    return (arr[i/8] >> (i%8)) & 1;
}

void setarr(int i) {
    arr[i/8] |= (1 << (i%8));
}

void sieve() {
    numSmallPrimes = 0;

    for (int i = 2; i <= SQRTMAX; i++) {
        if (!access(i)) {
            for (int j = 2; i * j <= SQRTMAX; j++)
                set(i*j);
        }
    }

    for (int i = 2; i < SQRTMAX; i++) {
        if (!access(i)) {
            smallPrimes[numSmallPrimes] = i;
            numSmallPrimes++;
            if (i % 2 == 0 || i % 5 == 0) continue;
            long v = modInverse(10, i);
            if (accessarr(v)) continue;
            setarr(v);
            ans += v;
        }
    }

    for (int segment = 1; segment * SQRTMAX <= MAX; segment++) {
        long low = segment * SQRTMAX;
        int v1 = low + SQRTMAX;
        int v2 = MAX + 1;
        int high;
        if (v1 < v2) high = v1;
        else high = v2;
        memset(IS_PRIME, 0, sizeof(IS_PRIME));

        for (int i = 0; i < numSmallPrimes; i++) {
            int p = smallPrimes[i];
            long start = ((long)low + p - 1) / p * p;
            if ((long) p*p > start) start = (long) p*p;
            for (long j = start; j < high; j += p) set(j - low);
        }
        for (int i = 0; i < high - low; i++) {
            if (!access(i)) {
                long v = modInverse(10, low+i);
                if (accessarr(v)) continue;
                setarr(v);
                ans += v;
            }
        }
    }
}

int main(void) {
    //let n = 10a+b. If m is a divisibility multiplier, then p | 10a+b <=> p | a+mb
    //a = -b/10 mod p <=> a = -mb mod p, which means m = 1/10 mod p.
    //for example, the example of p=113 gives m=1/10 mod 113 = 340/10 = 34 mod 113.
    //we can do this efficiently using extended gcd.
    sieve();
    printf("%ld\n", ans);
    return 0;
}