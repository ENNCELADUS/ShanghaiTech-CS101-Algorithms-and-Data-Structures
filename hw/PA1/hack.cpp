#include <cstdio>
#include <iostream>
#include <random>
#include <algorithm>
using namespace std;

const int MAXN = 100005;
int a[MAXN];
int current_value;
mt19937 engine;

void buildArray(int first, int last, int pivotStrategy)
{
    if (first > last)
        return;
    int n = last - first + 1;
    if (pivotStrategy == 2)
    {
        uniform_int_distribution<int> dist(0, n - 1);
        int pos = dist(engine); // random pivot
        int pivot_index = first + pos;
        a[pivot_index] = current_value--;
        buildArray(first, pivot_index - 1, pivotStrategy);
        buildArray(pivot_index + 1, last, pivotStrategy);
    }
    else if (pivotStrategy == 3)
    {
        if (n == 1)
        {
            a[first] = current_value--;
            return;
        }
        uniform_int_distribution<int> dist1(0, n - 1);
        uniform_int_distribution<int> dist2(0, n - 2);
        uniform_int_distribution<int> dist3(0, n - 3);

        int pos1 = dist1(engine);
        int pos2 = dist2(engine);
        int pos3 = dist3(engine);

        pos3 += pos3 >= pos2;
        pos3 += pos3 >= pos1;
        pos2 += pos2 >= pos1;

        int temp[3] = {pos1, pos2, pos3};
        sort(temp, temp + 3);

        int pivot_index = first + temp[1];

        a[pivot_index] = current_value--;

        buildArray(first, pivot_index - 1, pivotStrategy);
        buildArray(pivot_index + 1, last, pivotStrategy);
    }
}

int main()
{
    int pivotStrategy, seed;
    scanf(" %d %d", &pivotStrategy, &seed);
    current_value = MAXN;

    engine.seed(seed);

    if (pivotStrategy == 1)
    {
        for (int i = 0; i < MAXN; ++i)
        {
            a[i] = i;
        }
    }
    else if (pivotStrategy == 2)
    {
        buildArray(0, MAXN - 1, 2);
    }
    else if (pivotStrategy == 3)
    {
        buildArray(0, MAXN - 1, 3);
    }

    for (int i = 0; i < MAXN; ++i)
    {
        cout << a[i] << " ";
    }
    return 0;
}
