#include <iostream>
#include <cmath>
using namespace std;

/* Function to compute (base^exp) % mod */
long long power(long long base, long long exp, long long mod)
{
    long long result = 1;
    while(exp > 0)
    {
        if(exp % 2 == 1)
            result = (result * base) % mod;

        base = (base * base) % mod;
        exp = exp / 2;
    }
    return result;
}

int main()
{
    long long p, g;
    long long a, b;

    cout<<"Enter prime number (p): ";
    cin>>p;

    cout<<"Enter primitive root (g): ";
    cin>>g;

    cout<<"Enter private key of User A: ";
    cin>>a;

    cout<<"Enter private key of User B: ";
    
    cin>>b;

    // Public keys
    long long A = power(g, a, p);
    long long B = power(g, b, p);

    cout<<"Public key of A: "<<A<<endl;
    cout<<"Public key of B: "<<B<<endl;

    // Shared secret key
    long long keyA = power(B, a, p);
    long long keyB = power(A, b, p);

    cout<<"Shared key computed by A: "<<keyA<<endl;
    cout<<"Shared key computed by B: "<<keyB<<endl;

    return 0;
}