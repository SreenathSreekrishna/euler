//https://projecteuler.net/problem=271
//Modular Cubes, Part 1

#include <stdio.h>

long solutions[1000] = {0};
int solutionsLen = 1;
long mod = 1;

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

void addSolutions(long newMod, long residues[], long numResidues) {
    long newSolutions[1000];
    int newLen = 0;

    long inv = modInverse(mod % newMod, newMod);
    for (int i = 0; i < solutionsLen; i++) {
        for (int j = 0; j < numResidues; j++) {
            long t = (residues[j] - solutions[i]) * inv;
            t %= newMod;
            if (t < 0) t += newMod;
            long x = solutions[i] + mod * t;
            newSolutions[newLen++] = x;
        }
    }

    for (int i = 0; i < newLen; i++)
        solutions[i] = newSolutions[i];

    solutionsLen = newLen;

    long newModulus = mod * newMod;
    mod = newModulus;
}

int main(void) {
    //first, we must notice that the numbers given are products of distinct primes.
    //thus, the number of solutions to x^3 = 1 mod N is the same as the product of the
    //number of solutions to the same equation mod each of the primes p1 ... pn.
    //x^3 = 1 mod p has 3 solutions only when p = 1 mod 3, otherwise only 1 solution
    //to find the sum of these solutions, we can just run crt.
    long N = 13082761331670030; // N = 91
    int p = 2;
    while (N != 1) {
        if (N % p == 0) {
            N /= p;
            long res[3] = {1};
            if (p % 3 != 1) addSolutions(p, res, 1);
            else {
                //the other two solutions are (-1 +- sqrt(-3))/2
                int sneg3;
                for (int i = 0; i < p; i++) if ((i * i) % p == p-3) sneg3 = i;
                if (sneg3 % 2 == 1) {
                    res[1] = (sneg3 - 1) / 2;
                    res[2] = (-sneg3 - 1) / 2 + p;
                }
                else {
                    res[1] = (sneg3 + p - 1)/2;
                    res[2] = (p - sneg3 - 1)/2;
                }
                addSolutions(p, res, 3);
            }
        }
        p++;
    }
    long ans = -1;
    for (int i = 0; i<solutionsLen; i++) {
        ans += solutions[i];
    }
    printf("%ld\n", ans);
    return 0;
}