#include <bits/stdc++.h>
using namespace std;

// Disjoint Set
struct DSU
{
    int n;
    vector<int> parent, rank_;

    DSU(int n) : n(n), parent(n + 1), rank_(n + 1, 0)
    {
        for (int i = 1; i <= n; i++)
        {
            parent[i] = i;
        }
    }
    int findp(int v)
    {
        if (parent[v] == v)
            return v;
        parent[v] = findp(parent[v]);
        return parent[v];
    }
    bool unite(int a, int b)
    {
        a = findp(a);
        b = findp(b);
        if (a == b)
            return false;
        if (rank_[a] < rank_[b])
            swap(a, b);
        parent[b] = a;
        if (rank_[a] == rank_[b])
            rank_[a]++;
        return true;
    }
};

struct Edge
{
    int u, v;
    int w;
    int s; // 0 or 1 (non-special / special)
};

int n, m, K;
vector<Edge> edges;

pair<int, long long> getMSTinfo(int p)
{
    vector<array<long long, 5>> temp;
    temp.reserve(m);
    for (auto &e : edges)
    {
        long long costPrime = (long long)e.w + (long long)p * e.s;
        temp.push_back({costPrime, e.u, e.v, e.w, e.s});
    }
    sort(temp.begin(), temp.end(), [](auto &a, auto &b)
         { return a[0] < b[0]; });

    DSU dsu(n);
    int edgesUsed = 0;
    int specialCount = 0;
    long long sumWeights = 0LL;

    for (auto &info : temp)
    {
        int u = (int)info[1], v = (int)info[2];
        int wOriginal = (int)info[3];
        int s = (int)info[4];
        if (dsu.unite(u, v))
        {
            edgesUsed++;
            sumWeights += wOriginal;
            if (s == 1)
                specialCount++;
            if (edgesUsed == n - 1)
                break;
        }
    }
    return make_pair(specialCount, sumWeights);
}

int main()
{
    scanf("%d %d %d", &n, &m, &K);
    edges.resize(m);
    for (int i = 0; i < m; i++)
    {
        scanf("%d %d %d %d", &edges[i].u, &edges[i].v, &edges[i].w, &edges[i].s);
    }

    const int MAXP = 10001;
    int low = -MAXP, high = MAXP;

    long long bestAnswer = -1;

    while (low <= high)
    {
        int mid = (low + high) / 2;
        auto [spCount, sumW] = getMSTinfo(mid);

        if (spCount < K)
        {
            high = mid - 1;
        }
        else if (spCount > K)
        {
            low = mid + 1;
        }
        else
        {
            if (bestAnswer < 0 || sumW < bestAnswer)
            {
                bestAnswer = sumW;
            }
            high = mid - 1;
        }
    }

    cout << bestAnswer << endl;
    return 0;
}
