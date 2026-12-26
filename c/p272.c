//https://projecteuler.net/problem=272
//Modular Cubes, Part 2

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define LIMIT 100000000000L
#define MAX 6426322
#define SQRTMAX 2535

unsigned char IS_PRIME[SQRTMAX/8 + 1] = {0};
long primes1[500000];
long primes2[500000];
int numPrimes1;
int numPrimes2;
int smallPrimes[1000];
int numSmallPrimes;
long primes2combos[2000000];
long combosPref[2000000];
int numCombos = 0;
__int128_t ans = 0;

int access(int i) {
    return (IS_PRIME[i/8] >> (i%8)) & 1;
}

void set(int i) {
    IS_PRIME[i/8] |= (1 << (i%8));
}

void sieve() {
    numPrimes1 = 0;
    numPrimes2 = 0;
    numSmallPrimes = 0;

    for (int i = 2; i <= SQRTMAX; i++) {
        if (!access(i)) {
            for (int j = 2; i * j <= SQRTMAX; j++)
                set(i*j);
        }
    }

    for (int i = 2; i < SQRTMAX; i++) {
        if (!access(i)) {
            if (i % 3 == 1 || i == 3) primes1[numPrimes1++] = i;
            if (i % 3 == 2) primes2[numPrimes2++] = i;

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
                if ((low+i) % 3 == 1) primes1[numPrimes1++] = low+i;
                if ((low+i) % 3 == 2) primes2[numPrimes2++] = low+i;
            }
        }
    }
}

int findComboIdx(long val) {
    //finds the index of the max element in combos <= val.
    int l = 0, r = numCombos - 1;
    int idx = -1;

    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (primes2combos[mid] <= val) {
            idx = mid;
            l = mid + 1;
        }
        else {
            r = mid - 1;
        }
    }
    return idx;
}

void constructSolutions(int numLeft, long val, int primes1Start) {
    if (val > LIMIT) return;
    if (numLeft == 0) {
        long lim = LIMIT / val;
        int idx = findComboIdx(lim);
        long sum = combosPref[idx];
        if (val % 3 != 0) {
            int idx3 = findComboIdx(lim / 3);
            sum += 3*combosPref[idx3];
        }
        ans += val * sum;
        return;
    }
    long l = LIMIT / val;
    for (int i = primes1Start; i<numPrimes1; i++) {
        long power = primes1[i];
        if (power == 3) power *= 3;
        if (power > l) break;
        while (power <= l) {
            constructSolutions(numLeft - 1, power*val, i+1);
            power *= primes1[i];
        }
    }
}

void constructCombos(int start, long val) {
    if (val > MAX) return;
    primes2combos[numCombos++] = val;
    long l = MAX / val;
    for (int i = start; i < numPrimes2; i++) {
        if (primes2[i] > l) break;
        long power = primes2[i];
        while (power <= l) {
            constructCombos(i+1, val * power);
            if (power > l / primes2[i]) break;
            power *= primes2[i];
        }
    }
}

int cmp(const void *a, const void *b) {
    if (*(long *)a > *(long *)b) return 1;
    if (*(long *)a < *(long *)b) return -1;
    return 0;
}

int main(void) {
    //from the comment in p271, we can see that C(n) = 242 means the number of solutions is 243
    //(including 1). We can find that each prime power contributes 3 if p = 1 mod 3, 1 otherwise.
    //however, for prime powers, 3^n also contributes 3 if n >= 2.
    //we can reduce the multiplication to addition by taking log base 3.
    //that tells us that there are exactly 5 factors in n contributing 3.
    //therefore exactly 5 prime powers dividing n are of the form 3^k k>=2 or p = 1 mod 3.
    //for n to have these 5 factors, the maximum prime dividing n is 10^11 / (7*9*13*19)
    //we can set this as the max for a segmented sieve to find all the primes.
    sieve();
    constructCombos(0, 1);
    qsort(primes2combos, numCombos, sizeof(long), cmp);
    long s = 0;
    for (int i = 0; i<numCombos; i++) {
        s += primes2combos[i];
        combosPref[i] = s;
    }
    constructSolutions(5, 1, 0);
    char anss[100];
    char anslen = 0;
    while (ans) {
        anss[anslen++] = ans%10 + 48;
        ans /= 10;
    }
    for (int i = anslen-1; i >=0; i--) printf("%c", anss[i]);
    printf("\n");
    return 0;
}