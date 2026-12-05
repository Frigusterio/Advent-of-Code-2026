#include <iostream>
#include <vector>
#include <set>
using namespace std;

constexpr int buttons = 9;

int pressButton(int button, int n)
{
    string s = to_string(n);
    string oct = "";
    switch (button)
    {
    case 0: // [/3]
        return n / 3;
    case 1: // [1->9]
        for (int i = 0; i < s.size(); i++)
        {
            if (s[i]=='1') s[i] = '9';
        }
        return stoi(s);
    case 2: // [oct]
        do{
            oct.push_back((n % 8) + '0');
            n /= 8;
        }while(n > 0);
        for (int i = 0; i < oct.size()/2; i++)
        {
            swap(oct[i],oct[oct.size()-1-i]);
        }
        return stoi(oct);
    case 3: // [*5]
        return 5*n;
    case 4: // [2]
        return 10*n+2;
    case 5: // [0->9]
        for (int i = 0; i < s.size(); i++)
        {
            if (s[i]=='0') s[i] = '9';
        }
        return stoi(s);
    case 6: // [3]
        return 10*n+3;
    case 7: // [bksp]
        return n/10;
    case 8: // [*9]
        return 9*n;
    default:
        return -1;
    }
}

vector<bool> reached(10000, false);
int result = 0;

void dfs(int n)
{
    if (n >= 10000) return;
    if (reached[n]) return;

    reached[n] = true;
    result += n;

    for (int i = 0; i < buttons; i++)
    {
        dfs(pressButton(i, n));
    }
}

signed main()
{
    dfs(0);
    cout << result << endl;
}