#include <bits/stdc++.h>
using namespace std;

// Disjoint Set Union (Union-Find)
struct DSU
{
    int n;
    vector<int> parent, rank_;
    DSU(int n) : n(n), parent(n + 1), rank_(n + 1, 0)
    {
        for (int i = 1; i <= n; i++)
            parent[i] = i;
    }
    int findPar(int v)
    {
        return (parent[v] == v ? v : parent[v] = findPar(parent[v]));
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
    // Prepare (modified cost, u, v, original weight w, special)
    vector<tuple<long long, int, int, long long, int>> temp;
    temp.reserve(edges.size());
    for (auto &e : edges)
    {
        long long mc = e.w + (e.special == 0 ? X : 0LL);
        temp.push_back({mc, e.u, e.v, e.w, e.special});
    }
    // Sort by modified cost
    sort(temp.begin(), temp.end(),
         [](auto &a, auto &b)
         {
             return get<0>(a) < get<0>(b);
         });

    DSU dsu(n);
    int specialCount = 0;
    long long totalWeight = 0;
    int edgesUsed = 0;

    for (auto &t : temp)
    {
        int u = get<1>(t);
        int v = get<2>(t);
        long long wOrig = get<3>(t);
        int sp = get<4>(t);

        if (dsu.unite(u, v))
        {
            edgesUsed++;
            totalWeight += wOrig;
            if (sp == 1)
                specialCount++;
            if (edgesUsed == n - 1)
                break; // MST is complete
        }
    }
    // If we fail to pick n-1 edges, MST does not exist for this X
    if (edgesUsed < n - 1)
    {
        return {-1, -1};
    }
    return {specialCount, totalWeight};
}

int main()
{
    // ifstream infile("sample2.in");

    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    vector<Edge> edges(m);

    for (int i = 0; i < m; i++)
    {
        scanf("%d %d %lld %d", &edges[i].u, &edges[i].v, &edges[i].w, &edges[i].special);
    }

    long long left = 0, right = 20000;
    long long ans = LLONG_MAX;
    bool found = false;

    while (left <= right)
    {
        long long mid = (left + right) / 2;
        auto [spCount, totW] = buildMST(edges, n, mid);

        if (spCount == -1)
        {
            right = mid - 1;
        }
        else if (spCount < k)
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
            ans = min(ans, totW);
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
