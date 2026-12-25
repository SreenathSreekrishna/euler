//https://projecteuler.net/problem=270
//Cutting Squares

#include <stdio.h>
#define MOD 100000000
#define N 30

int collinear(int a, int b) {
    if (a % N == 0 && b % N == 0) {
        a /= N; b /= N;
        return a == b || a == (b+1)%4 || a == (b+3) % 4;
    }
    if (a % N == 0) return (((a+1)%(4*N))/N == b/N || ((a-1+4*N)%(4*N))/N == b/N);
    if (b % N == 0) return (((b+1)%(4*N))/N == a/N || ((b-1+4*N)%(4*N))/N == a/N);
    return (a / N == b / N);
}

int main(void) {
    //notice that the problem is asking the number of ways to decompose the square into triangles
    //let C(a,b) be the number of ways to decompose the shape formed by the points labelled
    //a through b clockwise around the square into triangles. we can use dp to calculate this.
    //C(n) = C(0, 4n-1)
    long dp[4*N][4*N] = {{0}};
    for (int i = 0; i < 4*N-1; i++) dp[i][i+1] = 1;
    for (int len = 2; len < 4*N; len++) {
        for (int i = 0; i < 4*N-len; i++) {
            int j = i + len;
            dp[i][j] = 0;
            if (collinear(i,j) && !(i == 0 && j == 4*N-1)) continue;
            for (int k = i+1; k<j; k++) {
                dp[i][j] += dp[i][k] * dp[k][j];
                dp[i][j] %= MOD;
            }
        }
    }
    printf("%ld\n", dp[0][4*N-1]);
    return 0;
}