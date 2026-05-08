#include <iostream>
#include <bitset>
#include <string>
using namespace std;

bitset<64> simpleDESencrypt(bitset<64> data, bitset<64> key)
{
    for(int i=0;i<16;i++)
        data = (data ^ key) << 1 | (data >> 63);
    return data;
}

bitset<64> simpleDESdecrypt(bitset<64> data, bitset<64> key)
{
    for(int i=0;i<16;i++)
        data = (data >> 1) | (data << 63);
    return data ^ key;
}

int main()
{
    string text, key;

    cout<<"Enter 8-character plaintext: ";
    getline(cin,text);

    cout<<"Enter 8-character key: ";
    getline(cin,key);

    bitset<64> data, k;

    for(int i=0;i<8;i++)
    {
        data <<= 8;
        k <<= 8;
        data |= bitset<64>(text[i]);
        k |= bitset<64>(key[i]);
    }

    bitset<64> cipher = simpleDESencrypt(data,k);
    cout<<"Encrypted: "<<cipher<<endl;

    bitset<64> decrypted = simpleDESdecrypt(cipher,k);
    cout<<"Decrypted: "<<decrypted<<endl;

    return 0;
}