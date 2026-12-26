//https://projecteuler.net/problem=273
//Sum of Squares

#include <stdio.h>
#include <math.h>

typedef struct GInt {
    long x;
    long y;
} GInt;

long isSquare(long n) {
    long s = sqrtl(n);
    return (s*s == n)*s;
}

GInt decompose(long p) {
    for (long i = 1; i < p; i++) {
        long j = p - i*i;
        long v = isSquare(j);
        if (v) return (GInt) {i, v};
    }
    return (GInt) {0,0};
}

GInt mult(GInt a, GInt b) {
    return (GInt) {a.x*b.x - a.y*b.y, a.x*b.y + a.y*b.x};
}

long labs(long x) {
    if (x < 0) return -x;
    return x;
}

long min(long a, long b) {
    if (a < b) return a;
    return b;
}

long S(GInt factors[], int nfactors, int start, int mask[]) {
    if (start == nfactors) return 0;
    GInt value = (GInt) {1,0};
    for (int i = 0; i<nfactors; i++) {
        if (mask[i]) value = mult(value, factors[i]);
        else value = mult(value, (GInt) {factors[i].x, -factors[i].y});
    }
    long a = labs(value.x);
    long b = labs(value.y);
    long sum = min(a,b);
    for (int i = start; i < nfactors; i++) {
        mask[i] = 1;
        sum += S(factors, nfactors, i+1, mask);
        mask[i] = 0;
    }
    return sum;
}

int main(void) {
    long primes[16] = {5,13,17,29,37,41,53,61,73,89,97,101,109,113,137,149};
    GInt gprimes[16];
    long ans = 0;
    for (int i = 0; i < 16; i++) gprimes[i] = decompose(primes[i]);
    for (int i = 0; i<65536; i++) {
        int j = 0;
        int tmp = i;
        GInt vals[16];
        for (int k = 0; k<16; k++) {
            if (tmp % 2) vals[j++] = gprimes[k];
            tmp /= 2;
        }
        int mask[16] = {0};
        long s = S(vals, j, 0, mask);
        //for (int k = 0; k<j; k++) printf("%ld+%ldi ", vals[k].x, vals[k].y);
        //printf(": %ld\n", s);
        ans += s;
    }
    printf("%ld\n", ans);
    return 0;
}