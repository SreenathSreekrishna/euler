//https://projecteuler.net/problem=275
//Balanced Sculptures

#include <stdio.h>
#define ORDER 18
#define MAX_POS (ORDER * ORDER)

long ans = 0;
int bestSum[ORDER+1];

typedef struct State {
    int arr[ORDER][2*ORDER+1];
    int com;
} State;

typedef struct Position {
    int x;
    int y;
} Position;

void printState(State s) {
    for (int a = ORDER-1; a >= 0; a--) {
        for (int b = 0; b < 2*ORDER+1; b++) {
            if (s.arr[a][b]) printf("#");
            else printf(".");
        }
        printf("\n");
    }
    printf("\n");
}

int removeDupes(State s) {
    for (int y = 0; y < ORDER; y++) {
        for (int x = -ORDER; x <= ORDER; x++) {
            int a = s.arr[y][x + ORDER];
            int b = s.arr[y][-x + ORDER];
            if (a != b) return a > b;
        }
    }
    return 1;
}

void dfs(Position frontier[MAX_POS], int frontierLen, State prev, int numLeft, State mask) {

    if (numLeft == 0) {
        if (prev.com == 0 && removeDupes(prev)) ans++;
        return;
    }

    int limit = numLeft * (ORDER-1);
    if (prev.com > limit || prev.com < -limit) return;

    for (int idx = 0; idx < frontierLen; idx++) {
        Position curr = frontier[idx];
        State next = prev;
        next.arr[curr.y][curr.x + ORDER] = 1;
        next.com += curr.x;
        State nextMask = mask;
        Position nextFrontier[MAX_POS];
        int nextLen = 0;
        for (int j = idx+1; j < frontierLen; j++) {
            nextFrontier[nextLen++] = frontier[j];
        }

        Position pos[4];
        pos[0] = (Position) {curr.x-1, curr.y};
        pos[1] = (Position) {curr.x, curr.y-1};
        pos[2] = (Position) {curr.x+1, curr.y};
        pos[3] = (Position) {curr.x, curr.y+1};

        for (int i = 0; i < 4; i++) {
            if (pos[i].y < 0) continue;

            int y = pos[i].y;
            int x = pos[i].x + ORDER;

            if (next.arr[y][x]) continue;
            if (nextMask.arr[y][x]) continue;

            nextFrontier[nextLen++] = pos[i];
            nextMask.arr[y][x] = 1;
        }

        dfs(nextFrontier, nextLen, next, numLeft-1, nextMask);
    }
}

int main(void) {
    //we can bound the possible area that the blocks can be placed because of the bound on the 
    //manhattan distance of the blocks from the origin.
    //after that, we just use bruteforce dfs to solve.

    State p = {0};
    State mask = {0};
    Position frontier[MAX_POS] = {{-1, 0},{1, 0},{0, 1}};
    int frontierLen = 3;
    p.arr[0][ORDER] = 1;
    mask.arr[0][ORDER] = 1;

    for (int i = 0; i < 3; i++) mask.arr[frontier[i].y][frontier[i].x + ORDER] = 1;
    dfs(frontier, frontierLen, p, ORDER-1, mask);
    printf("%ld\n", ans);
    return 0;
}