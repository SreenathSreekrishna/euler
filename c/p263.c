//https://projecteuler.net/problem=263
//An Engineers' Dream Come True

#include <stdio.h>
#include <string.h>
#define MAX 1500000000
#define SQRTMAX 38730

unsigned char IS_PRIME[SQRTMAX/8 + 1] = {0};
long primes[75000000];
int numPrimes;
int smallPrimes[10000];
int numSmallPrimes;

int access(int i) {
    return (IS_PRIME[i/8] >> (i%8)) & 1;
}

void set(int i) {
    IS_PRIME[i/8] |= (1 << (i%8));
}

void sieve() {
    numPrimes = 0;
    numSmallPrimes = 0;

    for (int i = 2; i <= SQRTMAX; i++) {
        if (!access(i)) {
            for (int j = 2; i * j <= SQRTMAX; j++)
                set(i*j);
        }
    }

    for (int i = 2; i < SQRTMAX; i++) {
        if (!access(i)) {
            primes[numPrimes] = i;
            numPrimes++;

            smallPrimes[numSmallPrimes] = i;
            numSmallPrimes++;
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
                primes[numPrimes] = low + i;
                numPrimes++;
            }
        }
    }
}

int practical(long n) {
    if (n == 1) return 1;
    if (n % 2 != 0) return 0;

    long limit = 1;
    int remaining = n;

    for (int i = 0; i < numSmallPrimes; i++) {
        int p = smallPrimes[i];

        if (1LL * p * p > remaining)
            break;

        if (remaining % p == 0) {
            if (p > limit + 1) return 0;
            long sum = 1;
            long power = 1;

            while (remaining % p == 0) {
                remaining /= p;
                power *= p;
                sum += power;
            }

            limit *= sum;
        }
    }
    if (remaining > 1 && remaining > limit + 1)
        return 0;

    return 1;
}

int main(void) {
    //bruteforce...
    //finally learned how to do a segmented sieve properly
    sieve();
    int num = 0;
    long ans = 0;
    for (int i = 0; i < numPrimes-3; i++) {
        if (primes[i+1] - primes[i] == 6 && primes[i+2] - primes[i+1] == 6 && primes[i+3] - primes[i+2] == 6) {
            int n = (primes[i+1]+primes[i+2])/2;
            if (practical(n) && practical(n-4) && practical(n-8) && practical(n+4) && practical(n+8)) {
                num++;
                ans+=n;
                if (num >= 4) break;
            }
        }
    }
    printf("%ld\n", ans);
    return 0;
}