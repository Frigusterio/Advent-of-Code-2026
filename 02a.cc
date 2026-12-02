#include <iostream>
#include <vector>
using namespace std;

signed main()
{
    string in;
    cin >> in;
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