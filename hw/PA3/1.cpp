#include <bits/stdc++.h>
using namespace std;

// Disjoint Set Union (Union-Find) for Kruskal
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

// We'll store original edges, plus we can build "modified edges" as needed.
struct Edge
{
    int u, v;
    long long w;
    int special; // 0 or 1
};

// Global or local read of input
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

    // Helper function: build MST at a given X, return pair(#special_in_MST, total_original_weight).
    auto buildMST = [&](long long X)
    {
        // 1) Create a vector of (modified_cost, u, v, w_original, special) for sorting
        //    where modified_cost = w_original + (special==0 ? X : 0).
        vector<tuple<long long, int, int, long long, int>> temp;
        temp.reserve(m);
        for (auto &e : edges)
        {
            long long modCost = e.w + (e.special == 0 ? X : 0LL);
            temp.push_back({modCost, e.u, e.v, e.w, e.special});
        }

        // 2) Sort by modified cost
        sort(temp.begin(), temp.end(),
             [](auto &a, auto &b)
             { return get<0>(a) < get<0>(b); });

        DSU dsu(n);
        int usedEdges = 0;
        int specialCount = 0;
        long long totalOriginalWeight = 0;

        // 3) Kruskal
        for (auto &t : temp)
        {
            long long costModified = get<0>(t);
            int u = get<1>(t);
            int v = get<2>(t);
            long long wOrig = get<3>(t);
            int sp = get<4>(t);
            if (dsu.unite(u, v))
            {
                usedEdges++;
                totalOriginalWeight += wOrig;
                if (sp == 1)
                    specialCount++;
                if (usedEdges == n - 1)
                    break;
            }
        }

        // If we couldn't connect all n vertices, usedEdges < n-1 means no MST
        if (usedEdges < n - 1)
        {
            // We'll encode an impossible MST with specialCount = -1
            return make_pair(-1, -1LL);
        }
        return make_pair(specialCount, totalOriginalWeight);
    };

    // We do a binary search on X in [0, something large].
    // Because weights can be up to ~1e9, let's pick an upper bound ~1e9 (or a bit more).
    long long left = 0;
    long long right = 10000000000LL; // 1e10, safely above possible w + X
    bool found = false;
    long long ans = LLONG_MAX; // track best (minimum) original weight

    while (left <= right)
    {
        long long mid = (left + right) / 2;
        auto [spCount, totWeight] = buildMST(mid);
        if (spCount == -1)
        {
            // Not connected => effectively f(mid) is "undefined" but we treat it like fails to form MST
            // If we can't form MST, it doesn't help us, so let's try smaller X to see if we get fewer special edges?
            // Actually, if we can't form MST at all, it means we are ignoring many edges with large cost?
            // It's somewhat unusual; but typically we might just move X downward or upward based on normal logic.
            // In practice, let's move left up => maybe we need to pick cheaper edges.
            left = mid + 1;
            continue;
        }

        // we do have a valid MST => spCount = f(mid)
        if (spCount < k)
        {
            // We need *more* special edges => raise X so non-special edges cost more.
            left = mid + 1;
        }
        else if (spCount > k)
        {
            // We have *too many* special edges => reduce X so non-special edges become cheaper.
            right = mid - 1;
        }
        else
        {
            // spCount == k => a valid MST with exactly k special edges
            found = true;
            ans = min(ans, totWeight);
            // But let's see if we can do better by pushing for either smaller or bigger X:
            //   - Typically, once f(mid) == k, to see if there's another MST with the same #special but cheaper original weight,
            //     we continue the binary search in *either* direction.
            //   - A standard approach is to keep searching to the left (right = mid-1) or to the right (left = mid+1)
            //     because the MST is piecewise constant in intervals of X.
            //
            // We'll search to the left to see if a smaller mid also yields spCount == k (maybe leads to smaller original weight).
            // but typically, a smaller mid will cause spCount to be <= or < k.
            // For safety, let's do 'right = mid - 1' to look for a possible smaller penalty that still yields exactly k.
            right = mid - 1;
        }
    }

    if (!found)
    {
        // No MST with exactly k special edges
        cout << -1 << "\n";
    }
    else
    {
        cout << ans << "\n";
    }

    return 0;
}
