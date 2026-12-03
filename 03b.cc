#include <iostream>
#include <vector>
using namespace std;

#define pint pair<int, int>
#define x first
#define y second

bool hastree(const vector<string>& treemap, int i, int j)
{
    if (i < 0 or i >= treemap.size() or j < 0 or j > treemap[0].size()) return false;
    return treemap[i][j] == '#';
}

signed main()
{
    vector<string> treemap;
    vector<pint> treepos;
    string s;
    while (cin >> s)
    {
        for (int j = 0; j < s.size(); j++)
        {
            if (s[j] == '#') treepos.push_back(make_pair(treemap.size(), j));
        }
        treemap.push_back(s);
    }
    int n = treemap.size();
    int m = treemap[0].size();
    int result = 0;

    for (int t1 = 0; t1 < treepos.size()-1; t1++) for (int t2 = t1+1; t2 < treepos.size(); t2++)
    {
        pint p1 = treepos[t1];
        pint p2 = treepos[t2];
        if (hastree(treemap, p1.x + (p2.y - p1.y), p1.y - (p2.x - p1.x))
        and hastree(treemap, p2.x + (p2.y - p1.y), p2.y - (p2.x - p1.x))) result++;
    }
    

    cout << result / 2 << endl;
}