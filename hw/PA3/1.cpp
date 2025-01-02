#include <bits/stdc++.h>
using namespace std;

struct GraphEdge
{
    int start, end, weight, isSpecial;
};

int main()
{
    int numVertices, numEdges, k;
    scanf("%d %d %d", &numVertices, &numEdges, &k);
    int needNonSpecial = (numVertices - 1) - k;

    vector<GraphEdge> edges(numEdges);
    for (auto &edge : edges)
    {
        scanf("%d %d %d %d", &edge.start, &edge.end, &edge.weight, &edge.isSpecial);
    }

    // Lambda for finding the root in Union-Find
    auto findRoot = [&](int x, vector<int> &parent) -> int
    {
        while (parent[x] != x)
        {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    };

    // Binary search to find the optimal value
    long long leftVal = -1e6, rightVal = 1e6;
    long long bestVal = 0;
    bool feasible = false;

    while (leftVal <= rightVal)
    {
        long long midVal = leftVal + (rightVal - leftVal) / 2;

        // Adjust weights for non-special edges
        vector<GraphEdge> tempEdges = edges;
        for (auto &edge : tempEdges)
        {
            if (edge.isSpecial == 0)
            {
                edge.weight += midVal;
            }
        }

        // Sort edges by weight and then by isSpecial
        sort(tempEdges.begin(), tempEdges.end(), [&](const GraphEdge &a, const GraphEdge &b) -> bool
             {
            if (a.weight != b.weight)
                return a.weight < b.weight;
            return a.isSpecial < b.isSpecial; });

        // Initialize Union-Find structure
        vector<int> parent(numVertices + 1);
        for (int i = 1; i <= numVertices; ++i)
        {
            parent[i] = i;
        }

        int usedEdges = 0, nonSpecialCount = 0;
        long long totalCost = 0;

        for (const auto &edge : tempEdges)
        {
            int root1 = findRoot(edge.start, parent);
            int root2 = findRoot(edge.end, parent);

            if (root1 != root2)
            {
                parent[root1] = root2;
                usedEdges++;
                totalCost += edge.weight;
                if (edge.isSpecial == 0)
                {
                    nonSpecialCount++;
                }
                if (usedEdges == numVertices - 1)
                    break;
            }
        }

        if (usedEdges == numVertices - 1 && nonSpecialCount >= needNonSpecial)
        {
            feasible = true;
            bestVal = midVal;
            leftVal = midVal + 1;
        }
        else
        {
            rightVal = midVal - 1;
        }
    }

    if (feasible)
    {
        // Recompute with the bestVal to get the final cost
        vector<GraphEdge> finalEdges = edges;
        for (auto &edge : finalEdges)
        {
            if (edge.isSpecial == 0)
            {
                edge.weight += bestVal;
            }
        }

        sort(finalEdges.begin(), finalEdges.end(), [&](const GraphEdge &a, const GraphEdge &b) -> bool
             {
            if (a.weight != b.weight)
                return a.weight < b.weight;
            return a.isSpecial < b.isSpecial; });

        // Initialize Union-Find structure
        vector<int> parent(numVertices + 1);
        for (int i = 1; i <= numVertices; ++i)
        {
            parent[i] = i;
        }

        int usedEdgesFinal = 0, nonSpecialCountFinal = 0;
        long long totalCostFinal = 0;

        for (const auto &edge : finalEdges)
        {
            int root1 = findRoot(edge.start, parent);
            int root2 = findRoot(edge.end, parent);

            if (root1 != root2)
            {
                parent[root1] = root2;
                usedEdgesFinal++;
                totalCostFinal += edge.weight;
                if (edge.isSpecial == 0)
                {
                    nonSpecialCountFinal++;
                }
                if (usedEdgesFinal == numVertices - 1)
                    break;
            }
        }

        long long result = totalCostFinal - static_cast<long long>(needNonSpecial) * bestVal;
        cout << result << endl;
    }

    return 0;
}
