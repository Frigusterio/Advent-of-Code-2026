#include <iostream>
#include <vector>
#include <map>
using namespace std;

#define pint pair<int, int>
#define x first
#define y second

typedef pair<pint, string> Offset;
typedef pair<string, string> Between;

map<string, pint> positions{};
map<string, Offset> offsets{};
map<string, Between> betweens{};

pint findPos(string s)
{
    if (positions.contains(s)) return positions[s];
    if (offsets.contains(s)){
        Offset o = offsets[s];
        pint relToPos = findPos(o.second);
        pint pos = {relToPos.x + o.first.x, relToPos.y + o.first.y};
        return pos;
    }
    if (betweens.contains(s))
    {
        Between b = betweens[s];
        pint posa = findPos(b.first);
        pint posb = findPos(b.second); 
        pint pos = {(posa.x + posb.x) / 2,(posa.y + posb.y) / 2};
        return pos;
    }
    return {-1,-1};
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
            betweens[s] = between;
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
            offsets[s] = offset;
            break;
        }
    }

    pint shovel = findPos("SHOVEL");
    cout << shovel.x << ',' << shovel.y << endl;
}