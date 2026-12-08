#include <iostream>
#include <iomanip>
#include <vector>
#include <fstream>
#include <set>
#include <map>
using namespace std;

#define pint pair<int, int>
#define x first
#define y second

typedef pair<pint, string> Offset;
typedef pair<string, string> Between;
typedef pair<string, string> Extends;

map<string, pint> positions{};
map<string, set<Offset>> offsets{};
map<string, set<Offset>> offsets2{};
map<string, set<Between>> betweens{};
map<string, set<Extends>> extends{};

map<string, int> locationIDs{};
vector<string> idLocations{};

void findRelevantLocations(string s)
{
    if (locationIDs.contains(s)) return;
    locationIDs[s] = idLocations.size();
    idLocations.push_back(s);

    for (Offset o : offsets[s]) findRelevantLocations(o.second);
    for (Offset o : offsets2[s]) findRelevantLocations(o.second);
    for (Between b : betweens[s])
    {
        findRelevantLocations(b.first);
        findRelevantLocations(b.second);
    }
    for (Extends e : extends[s])
    {
        findRelevantLocations(e.first);
        findRelevantLocations(e.second);
    }
}

int gcd(int a, int b)
{
    if (a < b) swap(a, b);
    if (b == 0) return a;
    return gcd(b, a % b);
}

int lcm(int a, int b)
{
    return a*b / gcd(a, b);
}

void solveSystem(vector<vector<int>>& eqs)
{
    int numEqs = eqs.size();
    int eqSize = eqs[0].size();

    int I = 0;
    for (int j = 0; j < min(numEqs, eqSize); j++)
    {
        //if (j == 2) return;

        cout << "old eqsIj = " << eqs[j][j] << endl;

        if (eqs[I][j] == 0)
        {
            int i = I+1;
            while(i < eqs.size() and eqs[i][j] == 0) i++;

            if (i == eqs.size()) 
            {
                cout << "huh" << endl;
                continue;
            }
            else for (int k = 0; k < eqSize; k++)
            {
                swap(eqs[i][k], eqs[I][k]);
            } 
        }
        cout << "new eqsIj = " << eqs[I][j] << endl;

        for (int i = 0; i < numEqs; i++)
        {
            if (i == I or eqs[i][j] == 0) continue;
            int lcmijIj = lcm(abs(eqs[i][j]), abs(eqs[I][j]));

            cout << i << "," << j << ": lcm of " << eqs[i][j] << ", " << eqs[I][j] << "=" << lcmijIj << endl;

            int eqsij_lcm = lcmijIj / eqs[i][j];
            int eqsIj_lcm = lcmijIj / eqs[I][j];
            for (int k = 0; k < eqSize; k++)
            {
                eqs[i][k] = eqs[i][k]*eqsij_lcm - eqs[I][k]*eqsIj_lcm;
            }
        }
        cout << "outta here" << endl;
        I++;
    }
}

signed main()
{
    string s;
    while (cin >> s)
    {
        string x;
        char buf[16];
        cin.read(buf, 4);
        
        switch ((char)cin.peek())
        {
        case 'b': { //between
            Between between;
            cin >> x >> between.first >> x >> between.second;
            betweens[s].insert(between);
            Extends extends1 = {between.second, s};
            Extends extends2 = {between.first, s};
            extends[between.first].insert(extends1);
            extends[between.second].insert(extends2);
            break;
        }
        case 'a': { //at
            pint pos;
            cin >> x >> pos.x >> buf[0] >> pos.y;
            positions[s] = pos;
            break;
        }
        default: // offset
            Offset offset;
            cin >> offset.first.x >> buf[0] >> offset.first.y >> x >> offset.second;
            offsets[s].insert(offset);
            Offset offset2 = {{-offset.first.x, -offset.first.y}, s};
            offsets2[offset.second].insert(offset2);
            break;
        }
    }

    findRelevantLocations("X");

    int n = idLocations.size();
    vector<vector<int>> equations_x{};
    vector<vector<int>> equations_y{};
    
    for (int id = 0; id < n; id++)
    {
        string s = idLocations[id];
        if (positions.contains(s))
        {
            vector<int> eq(n+1, 0);
            eq[id] = 1;
            eq[n] = positions[s].x;
            equations_x.push_back(eq);
            eq[n] = positions[s].y;
            equations_y.push_back(eq);
        }
        for (Offset o : offsets[s])
        {
            vector<int> eq(n+1, 0);
            bool idEarlier = id < locationIDs[o.second];
            int sign = idEarlier ? 1 : -1;
            eq[id] = sign*1;
            eq[locationIDs[o.second]] = sign*-1;
            eq[n] = sign*o.first.x;
            equations_x.push_back(eq);
            eq[n] = sign*o.first.y;
            equations_y.push_back(eq);
        }
        for (Between b : betweens[s])
        {
            vector<int> eq(n+1, 0);
            bool idEarlier = id < locationIDs[b.first] and id < locationIDs[b.second];
            int sign = idEarlier ? 1 : -1;
            eq[id] = sign*2;
            eq[locationIDs[b.first]] = sign*-1;
            eq[locationIDs[b.second]] = sign*-1;
            equations_x.push_back(eq);
            equations_y.push_back(eq);
        }
    }

    cout << idLocations.size() << endl;

    int xid = locationIDs["X"];
    cout << "X: " << xid << endl;

    cout << equations_x.size() << "; " << equations_y.size() << endl;

    solveSystem(equations_x);
    solveSystem(equations_y);

    ofstream ofile("07.out");
    for (int i = 0; i < equations_x.size(); i++)
    {
        for (int j = 0; j < n+1; j++)
        {
            ofile << setw(3) << equations_x[i][j] << ' ';
        }
        ofile << endl;
    }
    for (int i = 0; i < equations_y.size(); i++)
    {
        for (int j = 0; j < n+1; j++)
        {
            ofile << setw(3) << equations_y[i][j] << ' ';
        }
        ofile << endl;
    }
    cout << equations_x[xid][n] / equations_x[xid][xid] << ',' << equations_y[xid][n] / equations_y[xid][xid] << endl;
}