//https://projecteuler.net/problem=262
//Mountain Range

#include <stdio.h>
#include <math.h>
#define CURVEEPS 2e-4
#define EPS 1e-8

double xval;

double h(double x, double y) {
    return (5000-0.005*(x*x+y*y+x*y)+12.5*(x+y) ) * exp( -(0.000001*(x*x+y*y)-0.0015*(x+y)+0.7));
}

double hprimezero(double x) {
    //derivative of h(x,0) wrt x (scaled)
    double t = x-1250;
    return (t*t - 2562500)*(t+500)-1000000*t;
}

double hprime(double x, double y, double dx, double dy) {
    //derivative of h(x,y) wrt x
    return (h(x+dx, y+dy) - h(x, y))/(dx);
}

double findMaxLinearHeight(double slope, double t) {
    // finds the maximum height on the line with slope slope through the point (t,t) on the xy plane
    double l = 0;
    double r = 1600;
    for (int i = 0; i<100; i++) {
        double mid = (l+r)/2;
        double midval = hprime(mid, slope*(mid - t)+t, EPS, EPS*slope);
        double lval = hprime(l, slope*(l - t)+t, EPS, EPS*slope);
        if (midval * lval > 0) l = mid;
        else r = mid;
    }
    xval = l;
    return h(l, slope*(l-t)+t);
}

double findy1(double x, double f) {
    //finds the value of y for which h(x,y) = f.
    double l = 0;
    double r = 1600;
    for (int i = 0; i<120; i++) {
        double mid = (l+r)/2;
        if ((h(x,mid)-f) * (h(x,r)-f) >= 0) r = mid;
        else l = mid;
    }
    return l;
}

double findy2(double x, double f) {
    //finds the value of y for which h(x,y) = f.
    double l = 0;
    double r = 1600;
    for (int i = 0; i<120; i++) {
        double mid = (l+r)/2;
        if ((h(x,mid)-f) * (h(x,l)-f) >= 0) l = mid;
        else r = mid;
    }
    return l;
}

int main(void) {
    //to determine f_min, we must find the minimum f for which the graph of f=h lies completely
    //within the 1600x1600 square. This will just be the value of f for which there is exactly
    //one solution for x when we plug in y=0.
    //we can differentiate h(x,0) and set it = 0 to find the point of tangency.
    //plugging that value back in, we can find f_min = h(x,0)
    //doing that, we get 1000000(x-1250) = ((x-1250)^2 - 2562500)(x - 750)
    //we can perform binsrch to find the value of x.
    //to find the min distance, we can split up the path into three parts.
    //the first part is a line from A tangent to the curve, the second is a path along the curve,
    //and the third is a line from B tangent to the curve.
    //to find the tangent from A, we can plug in h(x,a(x-200)+200) and differentiate to find the
    //turning point (i use manual differentiation using an epsilon)
    //then just manually integrate the curve using distance formula to get the answer.
    double l = 0;
    double r = 1600;
    for (int i = 0; i<100; i++) {
        double mid = (l+r)/2;
        if (hprimezero(mid) * hprimezero(l) > 0) l = mid;
        else r = mid;
    }
    double fmin = h(l,0);
    l = -1.0;
    r = 0.0;
    for (int i = 0; i<100; i++) {
        double mid = (l+r)/2;
        if ((findMaxLinearHeight(mid, 200)-fmin) * (findMaxLinearHeight(l,200)-fmin) > 0) l = mid;
        else r = mid;
    }
    double slope1 = l;
    double x1 = xval;
    double d1 = sqrtl(pow(x1 - 200, 2) + pow(slope1*(x1-200), 2));
    l = -16.0;
    r = 0;
    for (int i = 0; i<100; i++) {
        double mid = (l+r)/2;
        if ((findMaxLinearHeight(mid, 1400)-fmin) * (findMaxLinearHeight(l,1400)-fmin) > 0) l = mid;
        else r = mid;
    }
    double slope2 = 1/l;
    double y2 = xval;
    double d2 = sqrtl(pow(y2 - 1400, 2) + pow((y2-1400)/slope2, 2));

    double currx = x1;
    double endx = findy1(y2, fmin);
    double prevy = findy2(currx, fmin);
    double newy;
    double d3 = 0;
    double d4 = 0;

    while (currx <= endx) {
        currx += CURVEEPS;
        newy = findy2(currx, fmin);
        d3 += sqrtl(pow(newy - prevy, 2)+pow(CURVEEPS,2));
        prevy = newy;
    }

    currx = findy2(endx, fmin);
    prevy = findy1(currx, fmin);

    while (currx <= y2) {
        currx += CURVEEPS;
        newy = findy1(currx, fmin);
        d4 += sqrtl(pow(newy - prevy, 2)+pow(CURVEEPS,2));
        prevy = newy;
    }

    printf("%.3lf\n", d1+d2+d3+d4);

    return 0;
}