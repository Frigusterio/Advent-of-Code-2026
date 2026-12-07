#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <map>
using namespace std;

#define pint pair<int, int>
#define x first
#define y second

pint l1, l2, l3, l2026;

ostream& operator<<(ostream& out, const pint& p)
{
    return out << '{' << p.first << ", " << p.second << '}';
}

void calcTile(int i, int j, const map<int, set<int>>& wires, vector<vector<int>>& lights, set<int>& placed)
{
    if (i == 0 and j == 0)
    {
        for (auto entry : wires)
        {
            if (entry.second.size() != 2) continue;
            
            lights[i][j] = entry.first;
            placed.insert(entry.first);
            if (entry.first == 1) l1 = {i,j};
            if (entry.first == 2) l2 = {i,j};
            if (entry.first == 3) l3 = {i,j};
            if (entry.first == 2026) l2026 = {i,j};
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
            if (c == 1) l1 = {i,j};
            if (c == 2) l2 = {i,j};
            if (c == 3) l3 = {i,j};
            if (c == 2026) l2026 = {i,j};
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
        if (c == 1) l1 = {i,j};
        if (c == 2) l2 = {i,j};
        if (c == 3) l3 = {i,j};
        if (c == 2026) l2026 = {i,j};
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

    // done manually lao
    auto transform = [n](pint& p){
        p.first = n - p.first + 19;
        p.second = n - p.second + 25;
    };

    transform(l1);transform(l2);transform(l3);transform(l2026);
    cout << l1 << ", " << l2 << ", " << l3 << ", " << l2026 << endl;
}