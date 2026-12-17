//https://projecteuler.net/problem=261
//Pivotal Square Sums

#include <stdio.h>
#include <math.h>

long cf[1000000];
long answers[100000];
long pval;
long qval;

long gcd(long a, long b) {
    long tmp;
    while (b) {
        tmp = b;
        b = a%b;
        a = tmp;
    }
    return a;
}

long long sqrti(long long x) {
    //integer sqrt function that adjusts sqrtl that is sometimes a little off.
    //i found this to be much more efficient than doing a pure integer binsrch sqrt.
    if (x <= 0) return 0;
    long long r = sqrtl((long double) x);
    while (r * r > x) r--;
    return r;
}

long sqf(long n) {
    //square free part of n
    long sq = 1;
    for (long i = 2; i*i <= n; i++) {
        int yes = 0;
        while (n % i == 0) {
            n /= i;
            yes = !yes;
        }
        if (yes) sq *= i;
    }
    if (n > 1) sq *= n;
    return sq;
}

void doPell(long N) {
    //convergents to a^2 - Nb^2 = 1
    long a0 = sqrti(N);
    //write the remaining part as (p sqrt(N) - q)/r = 1/((pr sqrt(N) + qr)/(p^2 N - q^2))
    long p = 1;
    long q = a0;
    long r = 1;
    long an = a0;
    long length = 0;
    cf[0] = a0;
    while (an != 2*a0 || p != 1 || r != 1) {
        an = (a0*p*r + q*r)/(p*p*N - q*q);
        long tmpp = p*r;
        long tmpr = p*p*N - q*q;
        long tmpq = an*tmpr - q*r;
        long g = gcd(gcd(tmpp, tmpq), tmpr);
        p = tmpp/g;
        q = tmpq/g;
        r = tmpr/g;
        cf[++length] = an;
    }
    long index = (length % 2 + 1)*length - 1;
    if (length % 2 == 1) {
        for (int i = 1; i<=length; i++) {
            cf[length+i] = cf[i];
        }
    }
    p = 1;
    q = 0;
    while (index >= 0) {
        long tmp = cf[index]*p+q;
        q = p;
        p = tmp;
        index--;
    }
    pval = p;
    qval = q;
}


int main(void) {
    //we can simplify both sides using just the sum of consecutive squares formula to get
    //k(k+1)(2k+1)-(k-m-1)(k-m)(2k-2m-1) = (m+n)(m+n+1)(2m+2n+1) - n(n+1)(2n+1)
    //k(m+1)(k-m) = mn(m+n+1)
    //Let n = k-1+t to remove the condition that n>=k
    //=> k^2 = m(2k+t-1)(m+t)
    //=> (k - m(m+t))^2 = m(m+t)(m(m+t) + t-1)
    //Let r = m+t - 1 (1 <= m <= r)
    //=> (k-m(r+1))^2 = m(r+1)(m(r+1)+r-m) = m(r+1)(mr+r) = mr(m+1)(r+1)
    //Thus, we just need to find pairs (m,r) with mr(m+1)(r+1) perfect square to find a
    //corresponding value for k.
    //k = sqrt(mr(m+1)(r+1)) + m(r+1)
    //sqrt(mr(m+1)(r+1)) >= m(m+1)
    // => m(m+r+2) <= 10^10 => m(m+1) <= 5*10^9 => m <= 70710
    // => r <= (10^10 / m) - m - 2
    // Let m(m+1) = a^2 s.
    // Then r(r+1) = b^2 s for some integer b >= a
    // => (2r+1)^2 - s (2b)^2 = 1
    //n = r+k-m
    //Now, we just have to solve this pellian equation within the required bounds for r.
    //we can use the continued fraction of sqrt(s) to do this.

    long ans = 0;
    long answersLen = 0;
    for (long m = 1; m <= 70710; m++) {
        long s = sqf(m*(m+1));
        long a = sqrti((m*(m+1))/s);
        long bound = 2*((10000000000L / m) - m - 2)+1;
        doPell(s);
        //now we have pval^2 - s*qval^2 = 1.
        long x = pval;
        long y = qval;
        while (x <= bound) {
            if (x >= 2*m+1 && x%2 == 1 && y%2 == 0) {
                long r = (x-1)/2;
                long k = a*s*y/2+m*(r+1);
                //printf("%ld %ld %ld\n", m,r+k-m,k);
                if (k <= 10000000000L) {
                    int test = 1;
                    for (int i = 0; i<answersLen; i++) {
                        if (answers[i] == k) {
                            test = 0;
                            break;
                        }
                    }
                    if (test) {
                        answers[answersLen++] = k;
                        ans += k;
                    }
                }
            }
            long tmp = x*pval+s*y*qval;
            y = pval*y + qval*x;
            x = tmp;
        }
    }

    printf("%ld\n", ans);

    return 0;
}