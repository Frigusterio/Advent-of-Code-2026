#include <iostream>
#include <vector>
#define int long long
using namespace std;

string seed;

char getPassPasswordWordLetter(int n)
{
    if (n <= seed.size()) return seed[n-1];

    int i = 1;
    while ((int)seed.size() + i*(i+1)/2LL < n)    
        i++;

    int L = (int)seed.size() + i*(i+1)/2LL;
    return getPassPasswordWordLetter(i + L - n);
}

signed main()
{
    string x;
    int start, length;
    cin >> x >> seed >> x >> x >> start >> x >> x >> length;
    start += 100000000000000LL;

    for (int i = start; i < start+length; i++)
    {
        cout << getPassPasswordWordLetter(i);
    }
    cout << endl;    
}