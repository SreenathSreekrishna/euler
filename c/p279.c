//https://projecteuler.net/problem=279
//Triangles with Integral Sides and an Integral Angle

#include <stdio.h>
#define LIMIT 100000000

long gcd(long a, long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    long tmp;
    while (b) {
        tmp = b;
        b = a%b;
        a = tmp;
    }
    return a;
}

int main(void) {
    //By the cosine rule, cos theta = (a^2 + b^2 - c^2)/(2ab). This is rational when a,b,c are ints
    //The only values for which cos theta is rational is theta=60,90,120. (for integer degrees)
    //Thus, we just have to generate extended pythagorean triples using the characterization
    //(see p195) for a similar characterization
    //60  -> (a,b,c) = (2pq-q^2, p^2-q^2, p^2+q^2-pq) -> 2p^2 - q^2 + pq = (2p-q)(p+q)
    //90  -> (a,b,c) = (2pq, p^2-q^2, p^2+q^2)        -> 2p^2 + 2pq
    //120 -> (a,b,c) = (2pq+q^2, p^2-q^2, p^2+q^2+pq) -> 2p^2 + q^2 + 3pq
    long ans = LIMIT/3;
    for (long m = 1; m*m <= 6*LIMIT; m++) {
        for (long n = 3*((m/2)/3)-(m)%3; n <= 3*LIMIT/m; n+=3) {
            long p = (m+n)/3;
            long q = n-p;
            if (q <= 0) continue;
            long a,b,c,g;
            if (gcd(p,q) > 1) continue;
            for (int _ = 0; _<1; _++) {
                a = 2*p*q - q*q;
                b = p*p - q*q;
                c = p*p - p*q + q*q;
                if (a<=0 || b<=0 || c<=0 || a>=b) continue;
                g = gcd(a,b);
                if (g != 1 && g != 3) continue;
                if (g == 3) {
                    a /= 3; b/=3; c/=3;
                }
                ans += LIMIT/(a+b+c);
            }
            for (int _ = 0; _<1; _++) {
                a = 2*p*q + q*q;
                b = p*p - q*q;
                c = p*p + p*q + q*q;
                if (a<=0 || b<=0 || c<=0 || a>=b) continue;
                g = gcd(a,b);
                if (g != 1 && g != 3) continue;
                if (g == 3) {
                    a /= 3; b/=3; c/=3;
                }
                ans += LIMIT/(a+b+c);
            }
            for (int _ = 0; _<1; _++) {
                a = 2*p*q;
                b = p*p - q*q;
                c = p*p + q*q;
                if (a<=0 || b<=0 || c<=0 || a>=b) continue;
                g = gcd(a,b);
                if (g != 1 && g != 2) continue;
                if (g == 2) {
                    a /= 2; b/=2; c/=2;
                }
                ans += LIMIT/(a+b+c);
            }
        }
    }
    printf("%ld\n", ans);
    return 0;
}