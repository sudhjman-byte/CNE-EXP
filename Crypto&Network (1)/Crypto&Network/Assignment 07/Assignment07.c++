#include <iostream>
using namespace std;

/* Function to find modular inverse using Extended Euclidean */
int modInverse(int a, int m)
{
    a = a % m;
    for(int x = 1; x < m; x++)
        if((a * x) % m == 1)
            return x;
    return 1;
}

int main()
{
    int n;
    cout<<"Enter number of equations: ";
    cin>>n;

    int a[n], m[n];

    cout<<"Enter remainders (a_i):\n";
    for(int i=0;i<n;i++)
        cin>>a[i];

    cout<<"Enter moduli (m_i):\n";
    for(int i=0;i<n;i++)
        cin>>m[i];

    int M = 1;
    for(int i=0;i<n;i++)
        M *= m[i];

    int result = 0;

    for(int i=0;i<n;i++)
    {
        int Mi = M / m[i];
        int inv = modInverse(Mi, m[i]);

        result += a[i] * Mi * inv;
    }

    result = result % M;

    cout<<"Solution x = "<<result<<endl;

    return 0;
}