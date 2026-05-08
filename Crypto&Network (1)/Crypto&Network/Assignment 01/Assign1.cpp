#include <iostream>
#include <algorithm>
#include <cctype>
using namespace std;

/* ===================== CAESAR ===================== */

string caesarEncrypt(string text, int key)
{
    for(char &c : text)
    {
        if(isupper(c))
            c = (c - 'A' + key) % 26 + 'A';
        else if(islower(c))
            c = (c - 'a' + key) % 26 + 'a';
    }
    return text;
}

string caesarDecrypt(string text, int key)
{
    for(char &c : text)
    {
        if(isupper(c))
            c = (c - 'A' - key + 26) % 26 + 'A';
        else if(islower(c))
            c = (c - 'a' - key + 26) % 26 + 'a';
    }
    return text;
}

/* ===================== PLAYFAIR ===================== */

void generateMatrix(string key, char mat[5][5])
{
    bool used[26]={false};
    int r=0,c=0;

    for(char &x:key)
    {
        x=toupper(x);
        if(x=='J') x='I';
        if(!used[x-'A'])
        {
            mat[r][c++]=x;
            used[x-'A']=true;
            if(c==5){c=0;r++;}
        }
    }

    for(char x='A';x<='Z';x++)
    {
        if(x=='J') continue;
        if(!used[x-'A'])
        {
            mat[r][c++]=x;
            used[x-'A']=true;
            if(c==5){c=0;r++;}
        }
    }
}

string prepare(string text)
{
    string r="";
    for(char c:text)
        if(isalpha(c))
        {
            c=toupper(c);
            if(c=='J') c='I';
            r+=c;
        }

    for(int i=0;i<r.length();i+=2)
        if(i+1<r.length() && r[i]==r[i+1])
            r.insert(i+1,"X");

    if(r.length()%2) r+='X';
    return r;
}

void find(char m[5][5],char c,int &r,int &co)
{
    for(int i=0;i<5;i++)
        for(int j=0;j<5;j++)
            if(m[i][j]==c){r=i;co=j;}
}

string playfairEncrypt(string t,char m[5][5])
{
    string r="";
    for(int i=0;i<t.length();i+=2)
    {
        int r1,c1,r2,c2;
        find(m,t[i],r1,c1);
        find(m,t[i+1],r2,c2);

        if(r1==r2)
        {
            r+=m[r1][(c1+1)%5];
            r+=m[r2][(c2+1)%5];
        }
        else if(c1==c2)
        {
            r+=m[(r1+1)%5][c1];
            r+=m[(r2+1)%5][c2];
        }
        else
        {
            r+=m[r1][c2];
            r+=m[r2][c1];
        }
    }
    return r;
}
string playfairDecrypt(string t, char m[5][5])
{
    string r="";

    for(int i=0;i<t.length();i+=2)
    {
        int r1,c1,r2,c2;
        find(m,t[i],r1,c1);
        find(m,t[i+1],r2,c2);

        if(r1==r2)
        {
            r+=m[r1][(c1-1+5)%5];
            r+=m[r2][(c2-1+5)%5];
        }
        else if(c1==c2)
        {
            r+=m[(r1-1+5)%5][c1];
            r+=m[(r2-1+5)%5][c2];
        }
        else
        {
            r+=m[r1][c2];
            r+=m[r2][c1];
        }
    }
    return r;
}

/* ===================== HILL ===================== */

string hillEncrypt(string t,int k[2][2])
{
    if(t.length()%2) t+='X';
    string r="";

    for(int i=0;i<t.length();i+=2)
    {
        int p1=t[i]-'A';
        int p2=t[i+1]-'A';

        int c1=(k[0][0]*p1+k[0][1]*p2)%26;
        int c2=(k[1][0]*p1+k[1][1]*p2)%26;

        r+=char(c1+'A');
        r+=char(c2+'A');
    }
    return r;
}
int modInverse(int a)
{
    a = (a % 26 + 26) % 26;
    for(int i=1;i<26;i++)
        if((a*i)%26==1)
            return i;
    return -1;
}
string hillDecrypt(string t,int k[2][2])
{
    string r="";

    int det = k[0][0]*k[1][1] - k[0][1]*k[1][0];
    det = (det % 26 + 26) % 26;

    int invDet = modInverse(det);

    int inv[2][2];
    inv[0][0]= k[1][1]*invDet %26;
    inv[0][1]= -k[0][1]*invDet %26;
    inv[1][0]= -k[1][0]*invDet %26;
    inv[1][1]= k[0][0]*invDet %26;

    for(int i=0;i<2;i++)
        for(int j=0;j<2;j++)
            inv[i][j]=(inv[i][j]+26)%26;

    for(int i=0;i<t.length();i+=2)
    {
        int c1=t[i]-'A';
        int c2=t[i+1]-'A';

        int p1=(inv[0][0]*c1+inv[0][1]*c2)%26;
        int p2=(inv[1][0]*c1+inv[1][1]*c2)%26;

        r+=char(p1+'A');
        r+=char(p2+'A');
    }
    return r;
}

/* ===================== VIGENERE ===================== */

string vigenereEncrypt(string t,string key)
{
    string r="";
    for(int i=0,j=0;i<t.length();i++)
    {
        if(isalpha(t[i]))
        {
            r+=char((toupper(t[i])-'A'+toupper(key[j%key.length()])-'A')%26+'A');
            j++;
        }
        else r+=t[i];
    }
    return r;
}
string vigenereDecrypt(string t,string key)
{
    string r="";
    for(int i=0,j=0;i<t.length();i++)
    {
        if(isalpha(t[i]))
        {
            r+=char((toupper(t[i])-'A'-(toupper(key[j%key.length()])-'A')+26)%26+'A');
            j++;
        }
        else r+=t[i];
    }
    return r;
}

/* ===================== MAIN ===================== */
int main()
{
    int choice;
    cout<<"\n1 Caesar\n2 Playfair\n3 Hill\n4 Vigenere\nChoose: ";
    cin>>choice;
    cin.ignore();

    string text, keyStr;
    char mat[5][5];
    int keyMat[2][2];
    int shift;

    if(choice==1)
    {
        cout<<"Text: ";
        getline(cin,text);
        cout<<"Shift: ";
        cin>>shift;

        string enc = caesarEncrypt(text,shift);
        cout<<"Encrypted: "<<enc<<endl;
        cout<<"Decrypted: "<<caesarDecrypt(enc,shift)<<endl;
    }

    else if(choice==2)
    {
        cout<<"Text: ";
        getline(cin,text);
        cout<<"Key: ";
        getline(cin,keyStr);

        generateMatrix(keyStr,mat);
        text = prepare(text);

        string enc = playfairEncrypt(text,mat);
        cout<<"Encrypted: "<<enc<<endl;
        cout<<"Decrypted: "<<playfairDecrypt(enc,mat)<<endl;
    }

    else if(choice==3)
    {
        cout<<"Text (CAPS): ";
        getline(cin,text);

        cout<<"Enter 2x2 key matrix:\n";
        for(int i=0;i<2;i++)
            for(int j=0;j<2;j++)
                cin>>keyMat[i][j];

        string enc = hillEncrypt(text,keyMat);
        cout<<"Encrypted: "<<enc<<endl;
        cout<<"Decrypted: "<<hillDecrypt(enc,keyMat)<<endl;
    }

    else if(choice==4)
    {
        cout<<"Text: ";
        getline(cin,text);
        cout<<"Key: ";
        getline(cin,keyStr);

        string enc = vigenereEncrypt(text,keyStr);
        cout<<"Encrypted: "<<enc<<endl;
        cout<<"Decrypted: "<<vigenereDecrypt(enc,keyStr)<<endl;
    }

    return 0;
}


