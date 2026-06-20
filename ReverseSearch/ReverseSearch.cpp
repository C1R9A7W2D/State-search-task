#include <iostream>
#include <vector>
#include <assert.h>
#include <time.h>
#include "ReverseSearch.h"

using namespace std;

int a, b;
int vectorSize;
vector<int> v;
vector<int> prevNum;

void updateAllInds(int i)
{
    int nextPlusInd = i - 3;
    int nextMultInd = ((i + a) / 2) - a;

    updateInd(nextPlusInd, i);
    if ((i + a) % 2 == 0)
        updateInd(nextMultInd, i);
}

void updateInd(int nextInd, int i)
{
    if (0 <= nextInd && nextInd < vectorSize && v[i] + 1 < v[nextInd])
    {
        v[nextInd] = v[i] + 1;
        prevNum[nextInd] = i;
    }
}

int main()
{
    std::cin >> a >> b;

    assert(a <= b);
    vectorSize = b - a + 1;

    v = vector<int>(vectorSize, 9999);
    prevNum = vector<int>(vectorSize);

    clock_t start = clock();

    v[vectorSize - 1] = 0;

    for (int i = vectorSize - 1; i >= 0; i--)
    {
        updateAllInds(i);
    }

    clock_t end = clock();
    double seconds = (double)(end - start) / CLOCKS_PER_SEC;
    printf("The time: %f seconds\n", seconds);

    std::cout << "Shortest: " << v[0] << endl;
    cout << "Path: " << a << " ";
    int i = 0;
    while (prevNum[i] > 0) {
        i = prevNum[i];
        cout << i + a << " ";
    }
}
/* 
* Прямой поиск
* 2 10000001
* The time: 0.244000 seconds
* Обратный поиск
* 2 10000001
* The time: 0.211000 seconds
*/