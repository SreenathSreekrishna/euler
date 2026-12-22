//https://projecteuler.net/problem=268
//At Least Four Distinct Prime Factors Less Than 100

#include <stdio.h>
//#define LIMIT 1000
#define LIMIT 10000000000000000L

long primes[25] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97};

long findNumDiv(int numChosen, int startIndex, long currNum) {
    //finds the number of #s within the range divisible by atleast numChosen of the primes.
    if (numChosen == 0) return LIMIT / currNum;
    
    long total = 0;

    for (int i = startIndex; i <= 25-numChosen; i++) {
        if (currNum > (LIMIT - 1) / primes[i]) continue;
        total += findNumDiv(numChosen - 1, i+1, currNum * primes[i]);
    }
    
    return total;
}

int main(void) {
    //first, make a list of the possible combos of 4 primes chosen.
    //as there are 25 primes below 100, this list will have 25 choose 4 = 12650 numbers.
    //then, do inclusion exclusion.
    //we can omit everything after 13 because the primorial becomes too large

    long ans = 0;
    int coeff = 1;
    for (int i = 4; i<=13; i++) {
        ans += findNumDiv(i, 0, 1) * coeff;
        coeff *= -1;
        coeff *= i;
        coeff /= (i-3);
    }

    printf("%ld\n", ans);
    return 0;
}