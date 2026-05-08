#include <iostream>
using namespace std;

/* ===================== EUCLIDEAN ===================== */

int gcd(int a, int b)
{
    while(b != 0)
    {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

/* ===================== EXTENDED EUCLIDEAN ===================== */

int extendedGCD(int a, int b, int &x, int &y)
{
    if(b == 0)
    {
        x = 1;
        y = 0;
        return a;
    }

    int x1, y1;
    int gcd = extendedGCD(b, a % b, x1, y1);

    x = y1;
    y = x1 - (a / b) * y1;

    return gcd;
}

/* ===================== MAIN ===================== */

int main()
{
    int a, b;
    cout<<"Enter two numbers: ";
    cin>>a>>b;

    int g = gcd(a, b);
    cout<<"GCD (Euclidean): "<<g<<endl;

    int x, y;
    int g2 = extendedGCD(a, b, x, y);

    cout<<"GCD (Extended): "<<g2<<endl;
    cout<<"Coefficients x and y: "<<x<<" "<<y<<endl;

    return 0;
}