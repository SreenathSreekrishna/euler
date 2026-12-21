//https://projecteuler.net/problem=267
//Billionaire

#include <stdio.h>
#include <math.h>

double L(double t) {
    return (1000*log((2*t+1)/3) + 9*log(10))/log(t);
}

double Lprime(double t) {
    //L'(t) * log^2 (t) (as we are trying to find zeroes, i omitted the denominator)
    return (2000*log(t))/(2*t+1) + (-1000*log((2*t+1)/3) - 9*log(10))/t;
}

int main(void) {
    //notice that the final amount is just going to be (1-f)^a * (1+2f)^b, where a is the number
    //of tails and b is the number of heads among the 1000 throws.
    //we can rewrite this as A(f) = (1+2f)^1000 * (-1/2 + 3/(2(1+2f)))^a
    //let -1/2 + 3/(2(1+2f)) = t. Notice 0 <= t <= 1.
    //A(t) = (3/(2t+1))^1000 * t^a.
    //We want to maximize P(A) >= 10^9, where the constant a is binomially distributed.
    //A(t) >= 10^9 => t^a >= ((2t+1)/3)^1000 * 10^9 => a <= (1000log((2t+1)/3) + 9log10)/logt
    //Let L = (1000log((2t+1)/3) + 9log10)/logt. To maximize P(a <= L), we must maximize L.
    //To find the max for L, we can differentiate and use binsrch to find the zero.

    double t1 = 0.01;
    double t2 = 0.99; //not using 1 because there is a vertical asymptote.
    double t;
    for (int i = 0; i<120; i++) {
        t = (t1+t2)/2;
        if (Lprime(t) * Lprime(t1) >= 0) t1 = t;
        else t2 = t;
    }
    int l = L(t);
    double p = 0;
    for (int i = 1; i<=l; i++) {
        //p += 1000Ci / 2^1000
        double binomp = 1;
        for (int j = 1; j <= i; j++) {
            binomp *= (1001 - j);
            binomp /= j;
        }
        p += binomp;
    }
    for (int j = 0; j<1000; j++) p /= 2;
    printf("%.12f\n", p);
    return 0;
}