#include <iostream>
#include <vector>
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
map<string, set<Between>> betweens{};
map<string, set<Extends>> extends{};
set<string> currentlyLookingFor{};

bool lookingFor(string s) {return currentlyLookingFor.contains(s);}

pint findPos(string s)
{
    currentlyLookingFor.insert(s);
    cerr << "Looking for " << s << endl;
    for(int i = 0; i < 1000; i++){
        cerr << ' ' << '\b';
    }
    if (positions.contains(s)) 
    {
        currentlyLookingFor.erase(s);
        return positions[s];
    }
    if (betweens.contains(s)) for (Between b : betweens[s])
    {
        if (!lookingFor(b.first) and !lookingFor(b.second))
        {
            pint posa = findPos(b.first);
            pint posb = findPos(b.second); 
            pint pos = {(posa.x + posb.x) / 2,(posa.y + posb.y) / 2};
            currentlyLookingFor.erase(s);
            positions[s] = pos;
            return pos;
        }
    }
    if (extends.contains(s)) for (Extends e : extends[s])
    {
        if (!lookingFor(e.first) and !lookingFor(e.second))
        {
            pint posa = findPos(e.first);
            pint posb = findPos(e.second); 
            pint pos = {2*posb.x - posa.x, 2*posb.y - posa.y};
            currentlyLookingFor.erase(s);
            positions[s] = pos;
            return pos;
        }
    }
    if (offsets.contains(s)) for (Offset o : offsets[s])
    {
        if (s == "RKTM") cout << "\tChecking: " << o.second << endl;
        if (!lookingFor(o.second))
        {
            pint relToPos = findPos(o.second);
            pint pos = {relToPos.x + o.first.x, relToPos.y + o.first.y};
            currentlyLookingFor.erase(s);
            positions[s] = pos;
            return pos;
        }
    }
    cerr << "Sadness for " << s << endl;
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
            offsets[offset.second].insert(offset2);
            break;
        }
    }

    currentlyLookingFor.insert("X");
    pint barrel = findPos("X");
    cout << barrel.x << ',' << barrel.y << endl;
}