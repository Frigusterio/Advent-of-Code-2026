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
        int maxid = 0;
        int maxcount = 0;
        for (auto idpair : ids)
        {
            if (maxcount < idpair.second)
            {
                maxid = idpair.first;
                maxcount = idpair.second;
            }
        }
        result *= maxid;
        ids.erase(maxid);
    }
    cout << result << endl;
}