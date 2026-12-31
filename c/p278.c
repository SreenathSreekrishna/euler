//https://projecteuler.net/problem=278
//Linear Combinations of Semiprimes

#include <stdio.h>

int isPrime(long n) {
    if (n < 2) return 0;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0) return 0;
    return 1;
}

long f(long p, long q, long r) {
    //for pairwise coprime p,q,r, it turns out this has a closed form.
    //the closed form is 2pqr - pq - qr - pr
    return 2*p*q*r - p*q - q*r - r*p;
}

int main(void) {
    long primes[1000];
    int numPrimes = 0;
    long ans = 0;
    for (int i = 2; i<5000; i++) if (isPrime(i)) primes[numPrimes++] = i;
    for (int i = 0; i<numPrimes; i++)
    for (int j = i+1; j<numPrimes; j++)
    for (int k = j+1; k<numPrimes; k++)
        ans += f(primes[i], primes[j], primes[k]);
    printf("%ld\n", ans);
    return 0;
}