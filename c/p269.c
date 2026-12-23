//https://projecteuler.net/problem=269
//Polynomials with at Least One Integer Root

#include <stdio.h>
#include <string.h>
//#define LIMIT 5
#define LIMIT 16
#define OFFSET (9 * LIMIT)
#define SIZE (18 * LIMIT + 1)

long numPolynomials[2][SIZE][20][10][4] = {{{{{0}}}}};
//numPolynomials[cur][c1][c2][c3][c4]
//each ci represents the carry for one possible root.
//ci = carry for root -r_i.

int main(void) {

    //for the polynomial to have an integer factor, P_n (t) = 0 for some t in 0, -1, ... , -9
    //We can find all such polynomials using DP on the degree.
    //The only constant polynomial to satisfy this is 0.
    //If P_(10n+a)(x) has an integer factor, then tP_n(t) = -a for some a,t in 0,-1,..., -9.
    //Thus, to solve, we just have to keep track of the number of polynomials of a particular
    //degree satisfying P_n(t) = k for some k in 0...-9.
    //P_(10n+a)(-t) = k => -tP_n(-t) = k-a => P_n(-t) = (a-k)/t
    //just keeping track of # of polynomials does not quite work because of overlap (132 for eg)
    //therefore we must split the dp and classify cases based on last digit and possible t for
    //each last digit based on factors.

    long ans = 1;
    //trivial case where d = 0
    for (int i = 1; i < LIMIT; i++)
        ans *= 10;
    
    for (int d = 1; d <= 9; d++) {
        //find possible roots -m with m | d
        int roots[4];
        int rootCount = 0;
        for (int m = 1; m <= 9; m++) {
            if (d % m == 0)
                roots[rootCount++] = m;
        }

        //find bounds so we can offset the negatives in the dp.
        int b2 = 0, b3 = 0, b4 = 0;
        int size2 = 1, size3 = 1, size4 = 1;

        if (rootCount >= 2) {
            b2 = 9 / (roots[1] - 1);
            size2 = 2 * b2 + 2;
        }
        if (rootCount >= 3) {
            b3 = 9 / (roots[2] - 1);
            size3 = 2 * b3 + 2;
        }
        if (rootCount >= 4) {
            b4 = 9 / (roots[3] - 1);
            size4 = 2 * b4 + 2;
        }

        memset(numPolynomials, 0, sizeof(numPolynomials));

        int cur = 0;

        // initial carries after processing the last digit d (without offset).
        int i1 = OFFSET - d;
        int i2 = 0, i3 = 0, i4 = 0;

        if (rootCount >= 2) i2 = -d / roots[1] + b2;
        if (rootCount >= 3) i3 = -d / roots[2] + b3;
        if (rootCount >= 4) i4 = -d / roots[3] + b4;

        numPolynomials[cur][i1][i2][i3][i4] = 1;

        //process digits by lsb
        for (int deg = 1; deg < LIMIT; deg++) {

            int next = 1 - cur;
            memset(numPolynomials[next], 0, sizeof(numPolynomials[next]));

            for (int x1 = 0; x1 < SIZE; x1++) {
                for (int x2 = 0; x2 < size2; x2++) {
                    for (int x3 = 0; x3 < size3; x3++) {
                        for (int x4 = 0; x4 < size4; x4++) {

                            long ways =
                                numPolynomials[cur][x1][x2][x3][x4];

                            if (ways == 0) continue;

                            int c1 = x1 - OFFSET;

                            for (int a = 0; a <= 9; a++) {
                                int nx1 = OFFSET - (c1 + a);
                                int nx2 = 0, nx3 = 0, nx4 = 0;
                                if (rootCount >= 2) {
                                    int m = roots[1];
                                    int dead = 2 * b2 + 1;
                                    if (x2 == dead) nx2 = dead;
                                    else {
                                        int c = x2 - b2;
                                        int v = c + a;
                                        if (v % m != 0) nx2 = dead;
                                        else nx2 = -(v / m) + b2;
                                    }
                                }
                                if (rootCount >= 3) {
                                    int m = roots[2];
                                    int dead = 2 * b3 + 1;

                                    if (x3 == dead) nx3 = dead;
                                    else {
                                        int c = x3 - b3;
                                        int v = c + a;
                                        if (v % m != 0) nx3 = dead;
                                        else nx3 = -(v / m) + b3;
                                    }
                                }
                                if (rootCount >= 4) {
                                    int m = roots[3];
                                    int dead = 2 * b4 + 1;

                                    if (x4 == dead) nx4 = dead;
                                    else {
                                        int c = x4 - b4;
                                        int v = c + a;
                                        if (v % m != 0) nx4 = dead;
                                        else nx4 = -(v / m) + b4;
                                    }
                                }
                                numPolynomials[next][nx1][nx2][nx3][nx4] += ways;
                            }
                        }
                    }
                }
            }
            cur = next;
        }

        //final count from the array
        for (int x1 = 0; x1 < SIZE; x1++)
        for (int x2 = 0; x2 < size2; x2++)
        for (int x3 = 0; x3 < size3; x3++)
        for (int x4 = 0; x4 < size4; x4++) {
            long val = numPolynomials[cur][x1][x2][x3][x4];
            int hasRoot = (x1 == OFFSET);
            if (rootCount >= 2 && x2 == b2) hasRoot = 1;
            if (rootCount >= 3 && x3 == b3) hasRoot = 1;
            if (rootCount >= 4 && x4 == b4) hasRoot = 1;
            if (hasRoot)
                ans += val;
        }
    }

    printf("%ld\n", ans);
    return 0;
}