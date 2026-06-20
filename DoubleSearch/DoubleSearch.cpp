#include <iostream>
#include <vector>
#include <assert.h>
#include <time.h>
#include "DoubleSearch.h"
#include <queue>

using namespace std;

int a, b;
int vectorSize;
vector<int> v;
vector<int> vRev;
vector<int> prevNum;
vector<int> prevNumRev;
int res = 9999;
int crossInd;
queue<pair<int, int>> nextNums;
queue<pair<int, int>> nextNumsReverse;

void updateAllInds()
{
    size_t sz = nextNums.size();
    for (int j = 0; j < sz; j++)
    {
        pair<int, int> next = nextNums.front();
        nextNums.pop();
        updateInd(next);
    }
}

void updateInd(pair<int, int> next)
{
    int ind = next.first;
    int prevInd = next.second;

    if (0 <= ind && ind < vectorSize && v[prevInd] + 1 < v[ind] || prevInd == 0)
    {
        v[ind] = v[prevInd] + 1;
        prevNum[ind] = prevInd;

        if (vRev[ind] + v[ind] < res)
        {
            res = v[ind] + vRev[ind];
            crossInd = ind;
        }

        int nextPlusInd = ind + 3;
        int nextMultInd = ((ind + a) * 2) - a;

        nextNums.push(make_pair(nextPlusInd, ind));
        nextNums.push(make_pair(nextMultInd, ind));
    }
}

void updateAllIndsReverse()
{
    size_t sz = nextNumsReverse.size();
    for (int j = 0; j < sz; j++)
    {
        pair<int, int> next = nextNumsReverse.front();
        nextNumsReverse.pop();
        updateIndReverse(next);
    }
}

void updateIndReverse(pair<int, int> next)
{
    int ind = next.first;
    int prevInd = next.second;

    if (0 <= ind && ind < vectorSize && vRev[prevInd] + 1 < vRev[ind] || prevInd == vectorSize - 1)
    {
        vRev[ind] = vRev[prevInd] + 1;
        prevNumRev[ind] = prevInd;

        if (vRev[ind] + v[ind] < res)
        {
            res = v[ind] + vRev[ind];
            crossInd = ind;
        }

        int nextMinusInd = ind - 3;
        int nextDivInd = ((ind + a) / 2) - a;

        nextNumsReverse.push(make_pair(nextMinusInd, ind));
        if ((ind + a) % 2 == 0)
            nextNumsReverse.push(make_pair(nextDivInd, ind));
    }
}

int main()
{
    std::cin >> a >> b;

    assert(a <= b);
    vectorSize = b - a + 1;

    v = vector<int>(vectorSize, 9999);
    vRev = vector<int>(vectorSize, 9999);
    prevNum = vector<int>(vectorSize, -1);
    prevNumRev = vector<int>(vectorSize, -1);
    nextNums = queue<pair<int, int>>();
    nextNumsReverse = queue<pair<int, int>>();
    nextNums.push(make_pair(0, 0));
    nextNumsReverse.push(make_pair(vectorSize - 1, vectorSize - 1));

    clock_t start = clock();

    v[0] = -1;
    vRev[vectorSize - 1] = -1;

    for (int i = 0; i < vectorSize / 2; i++)
    {
        if (res < 9999)
            break;
        updateAllInds();
        updateAllIndsReverse();
    }

    clock_t end = clock();
    double seconds = (double)(end - start) / CLOCKS_PER_SEC;
    printf("The time: %f seconds\n", seconds);

    std::cout << "Shortest: " << res << endl;

    vector<int> path = vector<int>(res);
    int i = crossInd;
    int j = 0;
    while (i >= 0) {
        path[j++] = i + a;
        if (prevNum[i] != i) {  // Предыдущей узел равен этому же узлу только у самого первого узла
            i = prevNum[i];
        }
        else {
            break;
        }
    }

    cout << "Path: ";
    for (j = j - 1; j >= 0; j--)
    {
        i = path[j];
        cout << i << " ";
    }

    i = prevNumRev[crossInd];
    while (i >= 0 && i < vectorSize) {
        cout << i + a << " ";
        if (prevNumRev[i] != i) {  // Предыдущей узел равен этому же узлу только у самого первого узла
            i = prevNumRev[i];
        }
        else {
            break;
        }
    }
}
/*
2 10000001
The time: 0.004000 seconds
Shortest: 30
Path: 2 4 8 16 19 38 76 152 304 608 1216 1219 2438 2441 4882 9764 19528 19531 39062 78124 156248 312496 312499 624998 1249996 1249999 2499998 4999996 4999999 9999998 10000001
*/