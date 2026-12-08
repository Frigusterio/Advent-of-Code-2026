#include <iostream>
#include <vector>
using namespace std;

signed main()
{
    string x;
    string seed;
    int start, length;
    cin >> x >> seed >> x >> x >> start >> x >> x >> length;

    for (int n = 1; seed.size() < start - 1 + length; n++)
    {
        for (int i = 2*(n-1); i >= n-1; i--)
        {
            seed.push_back(seed[i]);
        }
    }
    cout << seed.substr(start - 1, length) << endl;
}