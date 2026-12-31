//https://projecteuler.net/problem=277
//A Modified Collatz Sequence

#include <stdio.h>
#define N 15

int main(void) {
    //go in reverse order, build up the congruence
    char seq[31] = "UDDDUdddDDUDDddDdDddDDUDDdUUDd";
    int len = 30;
    long val = 1;
    long mod = 1;
    for (int i = len-1; i>=0; i--) {
        mod *= 3;
        val *= 3;
        if (seq[i] == 'D') {
            continue;
        }
        else if (seq[i] == 'U') {
            //4a_n + 2 = res mod
            val -= 2;
            for (int j = 0; j<4; j++) {
                long n = val + j*mod;
                if (n%4 == 0) {
                    val = n/4;
                    break;
                }
            }
        }
        else if (seq[i] == 'd') {
            //2a_n - 1 = res mod
            val += 1;
            if (val % 2 == 0) val /= 2;
            else val = (val + mod) / 2;
        }
        else break;
    }
    printf("%ld %ld\n", val, mod);
    long ans = 1;
    for (int i = 0; i<N; i++) ans *= 10;
    ans -= (ans % mod);
    ans += mod;
    ans += val;
    printf("%ld\n", ans);
    return 0;
}