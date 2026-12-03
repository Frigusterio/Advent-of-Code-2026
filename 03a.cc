#include <iostream>
#include <vector>
using namespace std;

signed main()
{
    vector<string> treemap;
    string s;
    while (cin >> s) treemap.push_back(s);
    int n = treemap.size();
    int m = treemap[0].size();
    int result = 0;
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++)
    {
        if (treemap[i][j] == '#') for (int k = 1; i+k < n and j+k < m; k++)
        {
            if (treemap[i+k][j] == '#' and treemap[i][j+k] == '#' and treemap[i+k][j+k] == '#')
                result++;
        }
    }
    cout << result << endl;
}