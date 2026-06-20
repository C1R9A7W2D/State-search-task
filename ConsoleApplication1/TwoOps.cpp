#include <iostream>
#include <vector>
#include <assert.h>
#include <time.h>

using namespace std;

int main()
{
    int a, b;
    std::cin >> a >> b;

    vector<int> v = vector<int>(b - a + 1);
    vector<int> prev = vector<int>(b - a + 1);
    assert(a <= b);

    clock_t start = clock();

    v[0] = 0;

    for (int i = 1; i <= b - a; i++) {
        int curNumber = i + a;
        int prevPlusInd = i - 3;
        int prevDivInd = curNumber / 2 - a;

        if (prevPlusInd >= 0)
        {
            v[i] = v[prevPlusInd] + 1;
            prev[i] = prevPlusInd;
        }

        if (curNumber % 2 == 0)
        {
            if (prevPlusInd < 0 || v[prevDivInd] < v[prevPlusInd])
            {
                v[i] = v[prevDivInd] + 1;
                prev[i] = prevDivInd;
            }
        }
    }

    clock_t end = clock();
    double seconds = (double)(end - start) / CLOCKS_PER_SEC;
    printf("The time: %f seconds\n", seconds);

    std::cout << "Shortest: " << v[b - a] << endl;
    cout << "Path: " << b << " ";
    int i = b - a;
    while (i > 0) {
        i = prev[i];
        cout << i + a << " ";
    }
}