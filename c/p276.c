//https://projecteuler.net/problem=276
//Primitive Triangles

#include <stdio.h>
#define LIMIT 10000000

long memo[LIMIT+1] = {0};

long sumCase(long N, int r) {
    long rem = N - 3 - 2*r;
    if (rem < 0) return 0;
    long M = rem / 12;
    long A = (N - 2*r) / 3;
    long B = r/2 + 1;
    long m = M, a = A, b = B;
    long s1 = m*(m+1)/2;
    long s2 = m*(m+1)*(2*m+1)/6;
    return (m+1)*a*b + (3*a-4*b)*s1 - 12*s2;
}

long numSols(long N) {
    //number of solutions to 3x+2y+4z <= N (without the coprime condition)
    //split up k mod 6 and then just use discrete sums to solve.
    if (N < 3) return 0;
    return sumCase(N,0) + sumCase(N,1) + sumCase(N,2) + sumCase(N,3) + sumCase(N,4) + sumCase(N,5);
}

long ans(long N) {
    if (N < 3) return 0;
    if (memo[N]) return memo[N];
    long sol = numSols(N);
    for (long g = 2; g <= N; g++) sol -= ans(N / g);
    memo[N] = sol;
    return sol;
}

int main(void) {
    //we can use the following parameterization to simplify the problem: 
    //a,b,c = x+z,x+y+z,x+y+2z
    //if we let y,z >=0, x > 0, this generates all triples a<=b<=c 
    //satisfying the triangle inequality.
    //the perimeter condition then becomes 3x+2y+4z <= 10^7
    //the number of solutions to this equation can be calculated easily using a closed form.
    //let y+2z = k. then doing casework as k ranges from 0<=k<=5*10^6, we can find that the
    //number of solutions is (10^7 - 2k)/3 * (k/2 + 1), where the divisions are floors.
    //we can split k up mod 6 to find the closed form of the sum over all k.
    //however, notice I have omitted one key detail: x,y,z must not have a common factor.
    //to get the number of such triples, we can subtract off the number of triples having a common
    //factor for each common factor 2 <= g <= 10^7.
    //we can use a dp to build this up from smaller values until the final one.
    printf("%ld\n", ans(10000000));
    return 0;
}