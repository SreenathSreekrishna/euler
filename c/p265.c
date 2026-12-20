//https://projecteuler.net/problem=265
//Binary Circles

#include <stdio.h>
#define N 5
#define POW2 32

long ans = 0;

void findCircles(int arr[], int numDone, int usedArr[]) {
    // for (int i = 0; i<numDone + 2; i++) {
    //     printf("%d", arr[i]);
    // }
    // printf(" %d\n", numDone);
    if (numDone == POW2 - N + 1) {
        for (int i = POW2 - N + 1; i < POW2; i++) {
            int v = 0;
            for (int j = 0; j<N; j++) {
                v *= 2;
                v += arr[(i+j)%POW2];
            }
            //printf("%d %d\n", v, usedArr[v]);
            if (usedArr[v]) return;
        }
        long val = 0;
        for (int i = 0; i<POW2; i++) {
            val *= 2;
            val += arr[i];
        }
        ans += val;
        return;
    }
    int v = 0;
    for (int i = 0; i<N-1; i++) {
        v *= 2;
        v += arr[numDone+i];
    }
    if (!usedArr[2*v]) {
        usedArr[2*v] = 1;
        arr[numDone + N-1] = 0;
        findCircles(arr, numDone+1, usedArr);
        usedArr[2*v] = 0;
    }
    if (!usedArr[2*v+1]) {
        usedArr[2*v+1] = 1;
        arr[numDone + N-1] = 1;
        findCircles(arr, numDone+1, usedArr);
        usedArr[2*v+1] = 0;
    }
}

int main(void) {
    int arr[POW2] = {0};
    int usedArr[POW2] = {0};
    usedArr[0] = 1;
    findCircles(arr, 1, usedArr);
    printf("%ld\n", ans);
    return 0;
}