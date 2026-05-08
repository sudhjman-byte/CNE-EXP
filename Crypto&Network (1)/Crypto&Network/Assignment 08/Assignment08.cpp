#include <iostream>
using namespace std;

/* Function for modular exponentiation */
long long power(long long base, long long exp, long long mod)
{
    long long result = 1;
    while(exp > 0)
    {
        if(exp % 2 == 1)
            result = (result * base) % mod;

        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

/* Function to find GCD */
int gcd(int a, int b)
{
    while(b != 0)
    {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

/* Function to find modular inverse */
int modInverse(int e, int phi)
{
    for(int d = 1; d < phi; d++)
        if((e * d) % phi == 1)
            return d;
    return -1;
}

int main()
{
    int p, q;
    cout<<"Enter two prime numbers: ";
    cin>>p>>q;

    int n = p * q;
    int phi = (p - 1) * (q - 1);

    int e;
    cout<<"Enter public key (e): ";
    cin>>e;

    while(gcd(e, phi) != 1)
    {
        cout<<"Invalid e. Enter again: ";
        cin>>e;
    }

    int d = modInverse(e, phi);

    cout<<"Public key (e, n): ("<<e<<", "<<n<<")"<<endl;
    cout<<"Private key (d, n): ("<<d<<", "<<n<<")"<<endl;

    int msg;
    cout<<"Enter message (number): ";
    cin>>msg;

    int cipher = power(msg, e, n);
    cout<<"Encrypted: "<<cipher<<endl;

    int decrypted = power(cipher, d, n);
    cout<<"Decrypted: "<<decrypted<<endl;

    return 0;
}