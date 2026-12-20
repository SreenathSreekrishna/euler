//https://projecteuler.net/problem=264
//Triangle Centres

#include <stdio.h>
#include <math.h>
#define LIMIT 625000000LL

long double ans = 0;

typedef struct {
    long x, y;
} Point;

typedef struct {
    Point p[3];
} Triple;

long gcd(long a, long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    long tmp;
    while (b) {
        tmp = b;
        b = a%b;
        a = tmp;
    }
    return a;
}

long long sqrti(long long x) {
    //integer sqrt function that adjusts sqrtl that is sometimes a little off.
    //i found this to be much more efficient than doing a pure integer binsrch sqrt.
    if (x <= 0) return 0;
    long long r = sqrtl((long double) x);
    while (r * r > x) r--;
    return r;
}

long norm(Point p) {
    return p.x*p.x + p.y*p.y;
}

long double perimeter(Triple t) {
    long double d = 0;
    for (int i = 0; i<3; i++) {
        long x1 = t.p[i].x;
        long y1 = t.p[i].y;
        long x2 = t.p[(i+1)%3].x;
        long y2 = t.p[(i+1)%3].y;
        long double dist = sqrtl(powl(x1-x2, 2) + powl(y1-y2, 2));
        if (dist < 1) return 0;
        d += dist;
    }
    if (d > 1e5) return 0;
    // for (int i = 0; i<3; i++) {
    //     printf("(%lld, %lld)", t.p[i].x, t.p[i].x);
    // }
    // printf("\n");
    return d;
}

int cmp_point(Point a, Point b) {
    if (a.x != b.x) return a.x < b.x ? -1 : 1;
    if (a.y != b.y) return a.y < b.y ? -1 : 1;
    return 0;
}

void add(Point A, Point B, Point C) {
    if (norm(A) > LIMIT ||
        norm(B) > LIMIT ||
        norm(C) > LIMIT)
        return;

    if (A.x+B.x+C.x != 5 ||
        A.y+B.y+C.y != 0)
        return;

    if (norm(A) != norm(B) ||
        norm(B) != norm(C))
        return;

    int ab = cmp_point(A, B);
    int ac = cmp_point(A, C);

    //remove duplicates
    if (ab != 0 && ac != 0 && (ab > 0 || ac > 0))return;

    Triple t = {{A, B, C}};

    ans += perimeter(t);
}

void search(long m, long n) {
    long D = m*m+n*n;

    long L = sqrti(LIMIT/D);

    for (long l = -L; l <= L; l++) {

        // A = (5+ln, -lm)
        Point A = {5+l*n,-l*m};

        if (norm(A) > LIMIT) continue;

        long Q = 100+40*l*n;

        if (Q % D != 0)
            continue;

        long k2 = 3*l*l + Q/D;

        if (k2 <= 0)
            continue;

        long k = sqrti(k2);

        if (k*k != k2)
            continue;

        long px = -l*n;
        long py = l*m;

        long qx = k*m;
        long qy = k*n;

        if ((px+qx)%2 != 0 ||
            (py+qy)%2 != 0)
            continue;

        Point B = {(px+qx)/2,(py+qy)/2};

        Point C = {(px-qx)/2,(py-qy)/2};

        add(A, B, C);
    }
}

int main(void) {
    //we can write the vector from C to B as k(m,n) with m,n coprime.
    //because |B| = |C|, we can say that B+C = l(-n, m) for some integer l.
    //we know that A+B+C = (5,0) so we can solve for A using this equation.
    //equate the distance of A from the origin to that of B and C and form equations
    //relating k,l,m,n. simplifying, we get k^2 = 3l^2 + (100+40ln)/(m^2 + n^2)
    //A = (5+ln, -lm), B = ((km-ln)/2, (kn+lm)/2), C = ((-ln-km)/2, (lm-kn)/2).
    //thus, we should just loop over possible l,m,n over bounds and check for perfect squares.

    for (long m = 0; m <= 1000; m++) {
        for (long n = -1000; n <= 1000; n++) {
            if (gcd(m,n) != 1) continue;
            if (m == 0 && n != 1) continue;
            search(m,n);
        }
    }

    printf("%.4Lf\n", ans);

    return 0;
}
