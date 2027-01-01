//https://projecteuler.net/problem=280
//Ant and Seeds

#include <stdio.h>
#include <math.h>

double numSteps[32][32][25][2] = {0}; //[topmask][bottommask][antpos][seed?]

double findMovesAvg(int mask1, int mask2, int antpos, int seed) {
    //find the average of all legal moves from the position given.
    int positions[4] = {(antpos%5 != 0 ? antpos-1 : -1), (antpos%5 != 4 ? antpos+1 : -1), 
    antpos-5, antpos+5};
    int num = 0;
    double movesSum = 0;
    for (int i = 0; i<4; i++) {
        int p = positions[i];
        if (p < 0 || p >= 25) continue;
        num++;
        if (p < 5 && seed && !(mask1 & (1 << p))) movesSum += numSteps[mask1 | 1<<p][mask2][p][0];
        else if (p >= 20 && !seed && (mask2 & (1 << (p-20)))) movesSum += numSteps[mask1][mask2 & ~(1<<(p-20))][p][1];
        else movesSum += numSteps[mask1][mask2][p][seed];
    }
    return movesSum / (double) num;
}

int binSum(int n) {
    //sum of binary digits
    int x = 0;
    while (n) {
        x += n%2;
        n /= 2;
    }
    return x;
}

int main(void) {
    //https://en.wikipedia.org/wiki/Gauss%E2%80%93Seidel_method
    double err = 1;
    while (err > 1e-9) {
        err = 0;
        for (int i = 0; i<32; i++)
        for (int j = 0; j<32; j++)
        for (int k = 0; k<25; k++)
        for (int l = 0; l<2; l++) {
            if (binSum(i) + binSum(j) + l != 5) continue;
            if (binSum(i) == 5) {
                numSteps[i][j][k][l] = 0;
                continue;
            }
            double new = 1+findMovesAvg(i,j,k,l);
            err = fmax(err, fabs(new - numSteps[i][j][k][l]));
            numSteps[i][j][k][l] = new;
        }
    }
    printf("%lf\n", numSteps[0][31][12][0]);
    return 0;
}