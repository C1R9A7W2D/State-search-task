#include <iostream>
#include <vector>
#include <assert.h>
#include <time.h>
#include "ThreeOps.h"

using namespace std;

int a, b;
int vectorSize;
vector<int> v;
vector<int> prevNum;

void updateAllInds(int i)
{
    int nextPlusInd = i + 3;
    int nextMultInd = ((i + a) * 2) - a;
    int nextMinusInd = i - 2;

    updateInd(nextPlusInd, i);
    updateInd(nextMultInd, i);
    updateIndRecursive(nextMinusInd, i);
}

void updateInd(int nextInd, int i)
{
    if (0 < nextInd && nextInd < vectorSize && v[i] + 1 < v[nextInd])
    {
        v[nextInd] = v[i] + 1;
        prevNum[nextInd] = i;
    }
}

void updateIndRecursive(int nextInd, int i)
{
    if (0 < nextInd && nextInd < vectorSize && v[i] + 1 < v[nextInd])
    {
        v[nextInd] = v[i] + 1;
        prevNum[nextInd] = i;
        updateAllInds(nextInd);
    }
}

int main()
{
    std::cin >> a >> b;

    assert(a <= b);
    vectorSize = b - a + 1 + 2;

    v = vector<int>(vectorSize, 9999);
    prevNum = vector<int>(vectorSize);

    clock_t start = clock();

    v[0] = 0;

    for (int i = 0; i < vectorSize; i++)
    {
        updateAllInds(i);
    }

    clock_t end = clock();
    double seconds = (double)(end - start) / CLOCKS_PER_SEC;
    printf("The time: %f seconds\n", seconds);

    std::cout << "Shortest: " << v[b - a] << endl;
    cout << "Path: " << b << " ";
    int i = b - a;
    while (i > 0) {
        i = prevNum[i];
        cout << i + a << " ";
    }
}
/*
2 10000001
The time: 0.547000 seconds
Shortest: 30
Path: 10000001 9999998 4999999 4999996 2499998 1249999 1249996 624998 312499 312496 156248 78124 39062 19531 19528 9764 4882 2441 2438 1219 1216 608 304 152 76 38 19 16 8 4 2
*/