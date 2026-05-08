#include <iostream>
using namespace std;

/* Modular exponentiation */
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

/* Simple hash function */
int hashFunction(string msg)
{
    int hash = 0;
    for(char c : msg)
        hash += c;
    return hash % 100; // keep small
}

int main()
{
    string msg;
    cout<<"Enter message: ";
    getline(cin, msg);

    int hash = hashFunction(msg);
    cout<<"Message Hash: "<<hash<<endl;

    // small RSA keys
    int p = 3, q = 11;
    int n = p * q;
    int phi = (p - 1)*(q - 1);

    int e = 7; // public key
    int d = 3; // private key (mod inverse of e)

    // SIGN (using private key)
    int signature = power(hash, d, n);
    cout<<"Digital Signature: "<<signature<<endl;

    // VERIFY (using public key)
    int verifyHash = power(signature, e, n);

    cout<<"Verified Hash: "<<verifyHash<<endl;

    if(verifyHash == hash)
        cout<<"Signature Verified ✔"<<endl;
    else
        cout<<"Signature Invalid ❌"<<endl;

    return 0;
}