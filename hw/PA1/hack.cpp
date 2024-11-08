#include <cstdio>
#include <iostream>
#include <random>
#include <algorithm>
using namespace std;

const int MAXN = 100000;
const int MAX_INSERTION = 5;
int a[MAXN] = {0};
int original_index[MAXN] = {};

int current_value = 0;
mt19937 engine;

void buildArray(int first, int last, int pivotStrategy)
{
    if (first >= last)
        return;
    int n = last - first;
    if (n <= MAX_INSERTION)
    {
        for (int i = first; i < last; ++i)
            a[original_index[i]] = current_value++;
        return;
    }

    if (pivotStrategy == 2)
    {
        int pos = uniform_int_distribution<>(0, n - 1)(engine);
        int pivot_index = first + pos;

        // Assign the current maximum value to the pivot position
        a[original_index[pivot_index]] = current_value++;

        // Swap pivot to first position
        swap(original_index[first], original_index[pivot_index]);

        // Recursively build right subarrays
        buildArray(first + 1, last, 2);
    }
    else if (pivotStrategy == 3)
    {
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

        // Assign current values to first two positions
        a[original_index[first + temp[0]]] = current_value++;
        a[original_index[first + temp[1]]] = current_value++;

        // Swap the positions
        swap(original_index[first + temp[0]], original_index[first + 1]);
        swap(original_index[first + temp[1]], original_index[first]);

        // Recursively build remaining array
        buildArray(first + 2, last, 3);
    }
}

int main()
{
    // freopen("out.txt", "w", stdout);
    for (int i = 0; i < MAXN; i++)
    {
        original_index[i] = i;
    }
    int pivotStrategy, seed;
    scanf(" %d %d", &pivotStrategy, &seed);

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
        buildArray(0, MAXN, 2);
    }
    else if (pivotStrategy == 3)
    {
        buildArray(0, MAXN, 3);
    }

    for (int i = 0; i < MAXN; ++i)
    {
        cout << a[i] << " ";
    }
    return 0;
}