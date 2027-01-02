//https://projecteuler.net/problem=281
//Pizza Toppings

#include <stdio.h>
#define LIMIT 1000000000000000L
#define i128 __int128_t

int primes[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97};

int phi(int n) {
    int p = n;
    for (int i = 0; primes[i]*primes[i] <= n; i++) {
        if (n % primes[i]== 0) {
            p /= primes[i];
            p *= (primes[i] - 1);
 
            while (n % primes[i]== 0)
               n /= primes[i];
        }
    }
    if (n>1) {
        p -= p/n;
    }
    return p;
}

i128 C(int n, int r) {
    // binomial coefficient nCr (n choose r) n!/r!(n-r)!
    int done[50] = {0};
    i128 v = 1;
    for (int i = n-r+1; i<=n; i++) {
        v *= i;
        for (int j = 1; j<=r; j++) {
            if (!done[j] && v % j == 0) {
                v /= j;
                done[j]=1;
            }
        }
    }
    return v;
}

i128 g(int m, int n, int d) {
    //printf("hi: %d %d %d\n",m,n,d);
    //int k = m*n/d;
    i128 a = 1;
    i128 q = n/d;
    for (int i = 2; i<=m; i++) a *= C(i*q, q);
    //printf("%ld\n", (long)a);
    return phi(d) * a;
}

i128 f(int m, int n) {
    i128 s = 0;
    
    for (int i = 1; i*i <= n; i++) {
        if (n % i) continue;
        s += g(m,n,i) + (i*i == n ? 0 : g(m,n,n/i));
    }
    //printf(" ans %ld\n", s/(m*n));
    return s/(m*n);
}

int main(void) {
    //we can use burnside's lemma.
    //the naive lower bound is (mn)!/(mn(n!)^m), however we are not counting accurately for the
    //cases where each rotation of a state is not distinct from it. i.e. some cycle returns it
    //to the original state. to account for that, we must sum over all divisors of n, which are
    //the possible cycle lengths.
    //using inclusion exclusion, we get f(m,n) = (sum d | n of phi(d)*(mn/d)!/((n/d)!)^m)/mn

    int m = 2;
    int n = 1;
    i128 ans = 0;
    while (1) {
        n = 0;
        while (1) {
            n++;
            i128 val = f(m,n);
            if (val > LIMIT || val <= 0) break;
            ans += val;
        }
        if (n == 1) break;
        m++;
    }
    printf("%ld\n", (long) ans);
    return 0;
}