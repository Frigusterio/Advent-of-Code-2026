#include <iostream>
#include <vector>
#include <map>
using namespace std;

signed main()
{
    map<int,int> ids;
    int id;
    while (cin >> id)
    {
        if (ids.contains(id)) ids[id]++;
        else ids.emplace(id, 1);
    }
    int result = 1;
    for (int t = 0; t < 3; t++)
    {
        int minid = 0;
        int mincount = __INT_MAX__;
        for (auto idpair : ids)
        {
            if (mincount > idpair.second)
            {
                minid = idpair.first;
                mincount = idpair.second;
            }
        }
        result *= minid;
        ids.erase(minid);
    }
    cout << result << endl;
}