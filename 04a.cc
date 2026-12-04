#include <iostream>
#include <set>
#include <vector>
using namespace std;

signed main()
{
    int result = 0;
    string s;
    while (cin >> s)
    {
        set<char> presentset{};
        for (char c : s) if (c != '?') presentset.insert(c);
        int combsize = presentset.size();
        if (presentset.empty())
        {
            result++;
            continue;
        }

        vector<char> present{};
        for (char c : presentset) present.push_back(c);

        bool goodCombFound = false;
        while (combsize < s.size())
        {
            int combcount = 1;
            for (int i = 0; i < combsize; i++)
                combcount *= present.size();
            
            vector<int> comb(combsize, 0);
            
            for (int c = 0; c < combcount; c++)
            {
                bool goodComb = true;
                for (int i = 0; i < s.size(); i++)
                {
                    if (s[i] != '?' and s[i] != present[comb[i % combsize]])
                    {
                        goodComb = false;
                        break;
                    }
                }

                if (goodComb)
                {
                    goodCombFound = true;
                    break;
                }

                int p = 0;
                while (p < combsize and ++comb[p] >= present.size())
                {
                    comb[p] = 0;
                    p++;
                }
            }

            if (goodCombFound) break;
            else combsize++;
        }
        result += combsize;
    }
    cout << result << endl;
}