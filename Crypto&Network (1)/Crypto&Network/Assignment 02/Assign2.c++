#include <iostream>
#include <vector>
#include <string>
using namespace std;

/* ===================== RAIL FENCE ===================== */

string railEncrypt(string text, int key)
{
    vector<string> rail(key);
    int row = 0;
    bool down = false;

    for(char c : text)
    {
        rail[row] += c;

        if(row == 0 || row == key-1)
            down = !down;

        row += down ? 1 : -1;
    }

    string result = "";
    for(int i = 0; i < key; i++)
        result += rail[i];

    return result;
}

string railDecrypt(string cipher, int key)
{
    vector<vector<char>> rail(key, vector<char>(cipher.length(), '\n'));

    int row = 0;
    bool down;

    for(int i = 0; i < cipher.length(); i++)
    {
        if(row == 0) down = true;
        if(row == key-1) down = false;

        rail[row][i] = '*';
        row += down ? 1 : -1;
    }

    int index = 0;
    for(int i = 0; i < key; i++)
        for(int j = 0; j < cipher.length(); j++)
            if(rail[i][j] == '*' && index < cipher.length())
                rail[i][j] = cipher[index++];

    string result = "";
    row = 0;
    for(int i = 0; i < cipher.length(); i++)
    {
        if(row == 0) down = true;
        if(row == key-1) down = false;

        result += rail[row][i];
        row += down ? 1 : -1;
    }

    return result;
}

/* ===================== ROW COLUMN ===================== */

string rowColumnEncrypt(string text, int col)
{
    int row = (text.length() + col - 1) / col;
    vector<vector<char>> mat(row, vector<char>(col, 'X'));

    int k = 0;
    for(int i = 0; i < row; i++)
        for(int j = 0; j < col; j++)
            if(k < text.length())
                mat[i][j] = text[k++];

    string cipher = "";
    for(int j = 0; j < col; j++)
        for(int i = 0; i < row; i++)
            cipher += mat[i][j];

    return cipher;
}

string rowColumnDecrypt(string cipher, int col)
{
    int row = (cipher.length() + col - 1) / col;
    vector<vector<char>> mat(row, vector<char>(col));

    int k = 0;
    for(int j = 0; j < col; j++)
        for(int i = 0; i < row; i++)
            mat[i][j] = cipher[k++];

    string text = "";
    for(int i = 0; i < row; i++)
        for(int j = 0; j < col; j++)
            text += mat[i][j];

    return text;
}

/* ===================== MAIN ===================== */

int main()
{
    int choice;
    string text;

    cout<<"\n1 Rail Fence Cipher";
    cout<<"\n2 Row & Column Transposition";
    cout<<"\nChoose: ";
    cin>>choice;
    cin.ignore();

    if(choice == 1)
    {
        int key;
        cout<<"Enter text: ";
        getline(cin, text);
        cout<<"Enter number of rails: ";
        cin>>key;

        string enc = railEncrypt(text, key);
        cout<<"Encrypted: "<<enc<<endl;
        cout<<"Decrypted: "<<railDecrypt(enc, key)<<endl;
    }

    else if(choice == 2)
    {
        int col;
        cout<<"Enter text: ";
        getline(cin, text);
        cout<<"Enter number of columns: ";
        cin>>col;

        string enc = rowColumnEncrypt(text, col);
        cout<<"Encrypted: "<<enc<<endl;
        cout<<"Decrypted: "<<rowColumnDecrypt(enc, col)<<endl;
    }

    return 0;
}
