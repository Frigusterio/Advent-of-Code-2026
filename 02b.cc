#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool cmp(char a, char b)
{
    if (a == b) return false;
    if (a == 'r') return true;
    if (b == 'r') return false;
    if (a == 'v') return true;
    if (b == 'v') return false;
    if (a == 'b') return true;
    if (b == 'b') return false;
    if (a == 'g') return true;
    if (b == 'g') return false;
    if (a == 'y') return true;
    if (b == 'y') return false;
    if (a == 'o') return true;
    if (b == 'o') return false;
    cerr << "This shouldn't happen" << endl;
    return a < b;
}

signed main()
{
    string in;
    cin >> in;

    sort(in.begin(), in.end(), cmp);
    cerr << "Yeah" << endl;
    
    int distance = 0;
    for (int i = 0; i < in.size(); i++)
    {
        int move = 0;
        switch (in[i])
        {
        case 'r':
            move = 0;
            break;
        case 'o':
            move = 1;
            break;
        case 'y':
            move = 2;
            break;
        case 'g':
            move = 3;
            break;
        case 'b':
            move = 4;
            break;
        case 'v':
            move = 5;
            break;
        default:
            break;
        }
        distance += (move - distance % 6 + 5) % 6 + 1;
    }
    cout << distance << endl;
}