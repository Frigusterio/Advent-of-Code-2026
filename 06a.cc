#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <map>
using namespace std;

void calcTile(int i, int j, const map<int, set<int>>& wires, vector<vector<int>>& lights, set<int>& placed)
{
    if (i == 0 and j == 0)
    {
        for (auto entry : wires)
        {
            if (entry.second.size() != 2) continue;
            
            lights[i][j] = entry.first;
            placed.insert(entry.first);
            return;
        }
    }

    if (i == 0 or j == 0)
    {
        int prevLight = lights[max(0,i-1)][max(0,j-1)];
        const set<int>& candidates = wires.at(prevLight);
        for (int c : candidates)
        {
            if (wires.at(c).size() == 4 or placed.contains(c)) continue;

            lights[i][j] = c;
            placed.insert(c);
            return;
        }
    }

    int prevLight1 = lights[i][j-1];
    const set<int>& candidates1 = wires.at(prevLight1);
    int prevLight2 = lights[i-1][j];
    const set<int>& candidates2 = wires.at(prevLight2);
    for (int c : candidates1)
    {
        if (!candidates2.contains(c) or placed.contains(c)) continue;

        lights[i][j] = c;
        placed.insert(c);
        return;
    }
}

signed main()
{
    ifstream file("06.in");
    map<int, set<int>> wires{};
    int x;
    while (file >> x)
    {
        while (file.peek() == '-' or file.peek() == ',')
        {
            char c;
            int y;
            file >> c >> y;
            wires[x].insert(y);
            wires[y].insert(x);
        }
    }

    cout << "Size: " << wires.size() << endl;

    int n = 0;
    while (n*n < wires.size()) n++;

    vector<vector<int>> lights(n, vector<int>(n, -1));
    set<int> placed{};
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
    {
        calcTile(i, j, wires, lights, placed);
    }
    
    cout << lights[n/2][n/2] << endl;
}