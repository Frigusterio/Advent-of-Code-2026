#include <iostream>
#include <vector>
using namespace std;

signed main()
{
    string x;
    string s = "";
    while (cin >> x) s.append(x);

    for (int combsize = 1; combsize < s.size(); combsize++)
    {
        string comb(combsize, '?');

        bool good = true;

        for (int i = 0; good and i < s.size(); i++)
        {
            if (s[i] != '?')
            {
                if (comb[i % combsize] == '?')
                    comb[i % combsize] = s[i];
                else if (comb[i % combsize] != s[i])
                {
                    good = false;
                }
            }
        }

        if (good)
        {
            cout << combsize << endl;
            return 0;
        }
    }
    cout << "didn't find good" << endl;
}