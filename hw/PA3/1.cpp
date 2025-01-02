#include <bits/stdc++.h>
using namespace std;

// A Disjoint Set (Union-Find) data structure with path compression + union by rank.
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

// We will store the edges as (u, v, w, s).
// Then for each "penalty" p, we define cost'(edge) = w + p*s.
// We'll do Kruskal on cost'(edge) to find MST, then count how many special edges were picked,
// plus the sum of the original w for those edges.
struct Edge
{
    int u, v;
    int w;
    int s; // 0 or 1 (non-special / special)
};

int n, m, K;
vector<Edge> edges;

// This function runs a Kruskal MST with the cost' = w + p*s,
// returns (count_of_special_in_MST, sum_of_original_weights_in_MST).
pair<int, long long> getMSTinfo(int p)
{
    // Build a local vector of (cost', u, v, w, s) for sorting
    vector<array<long long, 5>> temp;
    // We'll store: {costPrime, u, v, w, s}
    temp.reserve(m);
    for (auto &e : edges)
    {
        long long costPrime = (long long)e.w + (long long)p * e.s;
        temp.push_back({costPrime, e.u, e.v, e.w, e.s});
    }
    // sort by cost'
    sort(temp.begin(), temp.end(), [](auto &a, auto &b)
         { return a[0] < b[0]; });

    DSU dsu(n);
    int edgesUsed = 0;
    int specialCount = 0;
    long long sumWeights = 0LL;

    for (auto &info : temp)
    {
        long long c = info[0];
        int u = (int)info[1], v = (int)info[2];
        int wOriginal = (int)info[3];
        int s = (int)info[4];
        if (dsu.unite(u, v))
        {
            edgesUsed++;
            sumWeights += wOriginal; // sum of original w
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
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m >> K;
    edges.resize(m);
    for (int i = 0; i < m; i++)
    {
        cin >> edges[i].u >> edges[i].v >> edges[i].w >> edges[i].s;
    }

    // We will binary-search on p in [-MAXP, +MAXP].
    // We only need to go slightly larger than the maximum w_i (10000),
    // but we'll pick a safe bound. E.g. ±10001.
    const int MAXP = 10001;
    int low = -MAXP, high = MAXP;

    long long bestAnswer = -1; // will store the minimum possible total weight among all MSTs with exactly K special edges.

    while (low <= high)
    {
        int mid = (low + high) / 2;
        auto [spCount, sumW] = getMSTinfo(mid);

        if (spCount < K)
        {
            // We have fewer special edges than needed => we want them to be cheaper => decrease p
            // So that next time, special edges are more favored in MST
            high = mid - 1;
        }
        else if (spCount > K)
        {
            // We have too many special edges => we want them to be more expensive => increase p
            low = mid + 1;
        }
        else
        {
            // spCount == K
            // This MST has exactly K special edges.
            // Record the cost if it's better, and then try to see if there's a smaller 'mid'
            // that still yields K special edges (to ensure we find the leftmost p in that plateau
            // — typically that also means minimal sumW if the MST is stable).
            if (bestAnswer < 0 || sumW < bestAnswer)
            {
                bestAnswer = sumW;
            }
            // Look left: maybe there's a smaller p that also yields exactly K special edges
            high = mid - 1;
        }
    }

    // By problem guarantee, there's at least one valid MST with exactly K special edges,
    // so bestAnswer should be set by now.
    cout << bestAnswer << "\n";
    return 0;
}
