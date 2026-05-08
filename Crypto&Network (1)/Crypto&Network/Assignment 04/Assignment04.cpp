#include <iostream>
#include <string>
using namespace std;

string xorOperation(string data, string key)
{
    string result = "";
    for(int i = 0; i < data.length(); i++)
        result += data[i] ^ key[i % key.length()];
    return result;
}

string aesEncrypt(string text, string key)
{
    string cipher = text;
    for(int round = 0; round < 10; round++)
        cipher = xorOperation(cipher, key);
    return cipher;
}

string aesDecrypt(string cipher, string key)
{
    string text = cipher;
    for(int round = 0; round < 10; round++)
        text = xorOperation(text, key);
    return text;
}

int main()
{
    string text, key;

    cout<<"Enter plaintext: ";
    getline(cin, text);

    cout<<"Enter AES key: ";
    getline(cin, key);

    string encrypted = aesEncrypt(text, key);
    cout<<"Encrypted: "<<encrypted<<endl;

    string decrypted = aesDecrypt(encrypted, key);
    cout<<"Decrypted: "<<decrypted<<endl;

    return 0;
}