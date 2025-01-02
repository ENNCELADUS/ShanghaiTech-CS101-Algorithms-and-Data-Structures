#include <bits/stdc++.h>
using namespace std;

// Disjoint Set Union for Kruskal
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

    int findPar(int v)
    {
        if (parent[v] == v)
            return v;
        return parent[v] = findPar(parent[v]);
    }

    bool unite(int a, int b)
    {
        a = findPar(a);
        b = findPar(b);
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
    long long w;
    int special; // 0 or 1
};

pair<int, long long> buildMST(const vector<Edge> &edges, int n, long long X)
{
    vector<tuple<long long, int, int, long long, int>> temp;
    temp.reserve(edges.size());
    for (auto &e : edges)
    {
        long long modCost = e.w + (e.special == 0 ? X : 0LL);
        temp.push_back({modCost, e.u, e.v, e.w, e.special});
    }

    // Sort by modified cost
    sort(temp.begin(), temp.end(),
         [](auto &a, auto &b)
         { return get<0>(a) < get<0>(b); });

    DSU dsu(n);
    int specialCount = 0;
    long long totalOriginalWeight = 0;

    // Kruskal
    for (auto &t : temp)
    {
        long long costModified = get<0>(t);
        int u = get<1>(t);
        int v = get<2>(t);
        long long wOrig = get<3>(t);
        int sp = get<4>(t);
        if (dsu.unite(u, v))
        {
            totalOriginalWeight += wOrig;
            if (sp == 1)
                specialCount++;
        }
    }

    return {specialCount, totalOriginalWeight};
}

int main()
{
    // ifstream infile("sample2.in");
    // if (!infile)
    // {
    //     cerr << "Unable to open file sample2.in";
    //     return 1;
    // }

    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);

    vector<Edge> edges(m);
    long long maxW = 0;
    for (int i = 0; i < m; i++)
    {
        scanf("%d %d %lld %d", &edges[i].u, &edges[i].v, &edges[i].w, &edges[i].special);
        maxW = max(maxW, edges[i].w);
    }

    // binary search on X in [0, large]
    long long left = 0;
    long long right = 1e10;
    bool found = false;
    long long ans = LLONG_MAX; // track minimum original weight

    while (left <= right)
    {
        long long mid = (left + right) / 2;
        auto [spCount, totWeight] = buildMST(edges, n, mid);
        if (spCount == -1)
        {
            left = mid + 1;
            continue;
        }

        if (spCount < k)
        {
            left = mid + 1;
        }
        else if (spCount > k)
        {
            right = mid - 1;
        }
        else
        {
            found = true;
            ans = min(ans, totWeight);
            right = mid - 1;
        }
    }

    if (!found)
    {
        cout << -1 << "\n";
    }
    else
    {
        cout << ans << "\n";
    }

    return 0;
}
