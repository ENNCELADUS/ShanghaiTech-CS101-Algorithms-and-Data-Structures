#include <bits/stdc++.h>

using namespace std;

// Solve multiple knapsack (with a mix of bounded / unbounded)
long long solveMultipleKnapsack(const vector<array<int, 3>> &items, int capacity)
{
    vector<long long> dp(capacity + 1, 0);

    for (auto &item : items)
    {
        int limit = item[0], weight = item[1], value = item[2];

        if (limit == -1)
        {
            // Unbounded knapsack update
            for (int curWeight = weight; curWeight <= capacity; curWeight++)
            {
                dp[curWeight] = max(dp[curWeight], dp[curWeight - weight] + value);
            }
        }
        else
        {
            // Bounded knapsack update
            int count = limit;
            int base = 1;

            while (base <= count)
            {
                int chunk = base;
                int chunkWeight = chunk * weight;
                int chunkValue = chunk * value;

                for (int curWeight = capacity; curWeight >= chunkWeight; curWeight--)
                {
                    dp[curWeight] = max(dp[curWeight], dp[curWeight - chunkWeight] + chunkValue);
                }
                count -= base;
                base <<= 1;
            }
            if (count > 0)
            {
                int chunkWeight = count * weight;
                int chunkValue = count * value;

                for (int curWeight = capacity; curWeight >= chunkWeight; curWeight--)
                {
                    dp[curWeight] = max(dp[curWeight], dp[curWeight - chunkWeight] + chunkValue);
                }
            }
        }
    }
    return dp[capacity];
}

// Solve fractional knapsack (weight divides value, ratio = value/weight is integer)
long long solveFractionalKnapsack(vector<array<int, 3>> items, int capacity)
{
    sort(items.begin(), items.end(), [&](auto &a, auto &b)
         { return (1LL * a[2] * b[1]) > (1LL * b[2] * a[1]); });

    long long totalValue = 0;
    long long remainingCapacity = capacity;

    for (auto &item : items)
    {
        long long limit = item[0], weight = item[1], value = item[2];
        if (remainingCapacity == 0)
            break;

        long long possibleWeight = (limit == -1) ? remainingCapacity : min(remainingCapacity, limit * weight);
        long long takeWeight = min(remainingCapacity, possibleWeight);

        long long ratio = value / weight;
        long long gained = takeWeight * ratio;
        totalValue += gained;

        remainingCapacity -= takeWeight;
    }

    return totalValue;
}

int main()
{
    int missionType, itemCount, capacity;
    scanf("%d %d %d", &missionType, &itemCount, &capacity);

    vector<array<int, 3>> items(itemCount);
    for (int i = 0; i < itemCount; i++)
    {
        scanf("%d %d %d", &items[i][0], &items[i][1], &items[i][2]);
    }

    long long result = 0;
    if (missionType == 1 || missionType == 2)
    {
        result = solveMultipleKnapsack(items, capacity);
    }
    else
    {
        result = solveFractionalKnapsack(items, capacity);
    }

    printf("%lld\n", result);
    return 0;
}
