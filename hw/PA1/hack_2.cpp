#include <cstdio>
#include <random>
#include <algorithm>
using namespace std;

const int MAXN = 100000;
const int MAX_INSERTION = 5;
int a[MAXN];
int current_value;
mt19937 engine;

void buildArray(int first, int last, int pivotStrategy)
{
    int n = last - first + 1;
    if (n <= MAX_INSERTION)
    {
        for (int i = first; i <= last; ++i)
            a[i] = current_value--;
        return;
    }

    int pivot_index;
    if (pivotStrategy == 2)
    {
        uniform_int_distribution<int> dist(0, n - 1);
        int pos = dist(engine); // Random pivot
        pivot_index = first + pos;
    }
    else if (pivotStrategy == 3)
    {
        uniform_int_distribution<int> dist1(0, n - 1);
        uniform_int_distribution<int> dist2(0, n - 2);
        uniform_int_distribution<int> dist3(0, n - 3);

        int pos1 = dist1(engine);
        int pos2 = dist2(engine);
        int pos3 = dist3(engine);

        pos2 += pos2 >= pos1;
        pos3 += pos3 >= pos2;
        pos3 += pos3 >= pos1;

        int temp[3] = {pos1, pos2, pos3};
        sort(temp, temp + 3);

        pivot_index = first + temp[1];
    }

    if (pivot_index != first)
    {
        swap(a[first], a[pivot_index]);
        pivot_index = first;
    }

    a[pivot_index] = current_value--;
    int low = first + 1;
    int high = last;

    while (true)
    {
        while (low <= high && a[low] < a[first])
            ++low;
        while (low <= high && a[high] > a[first])
            --high;
        if (low > high)
            break;
        swap(a[low], a[high]);
        ++low;
        --high;
    }
    swap(a[first], a[high]);
    pivot_index = high;

    buildArray(first, pivot_index - 1, pivotStrategy);
    buildArray(pivot_index + 1, last, pivotStrategy);
}

int main()
{
    int pivotStrategy, seed;
    scanf(" %d %d", &pivotStrategy, &seed);

    engine.seed(seed);
    current_value = MAXN;

    buildArray(0, MAXN - 1, pivotStrategy);

    // Efficient output
    for (int i = 0; i < MAXN; ++i)
    {
        printf("%d ", a[i]);
    }

    return 0;
}
