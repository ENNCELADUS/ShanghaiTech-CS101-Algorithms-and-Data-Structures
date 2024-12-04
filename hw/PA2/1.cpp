#include <bits/stdc++.h>
using namespace std;

struct Node
{
    int color;
    int left;
    int right;
};

typedef unsigned long long ull;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // std::ifstream inputFile("sample2.in");
    // if (!inputFile)
    // {
    //     std::cerr << "Unable to open file sample2.in";
    //     return 1; // Return an error code
    // }

    int n;
    cin >> n;

    // 1-based indexing
    vector<Node> tree(n + 1);

    // Read colors
    for (int i = 1; i <= n; ++i)
    {
        cin >> tree[i].color;
    }

    // Read children
    for (int i = 1; i <= n; ++i)
    {
        cin >> tree[i].left >> tree[i].right;
    }

    // Hash parameters
    const ull P = 1000003;
    const ull Q = 1000033;

    // Initialize hash and size arrays
    vector<ull> normal_hash(n + 1, 0);
    vector<ull> mirror_hash(n + 1, 0);
    vector<int> size_val(n + 1, 0);

    // Iterative post-order traversal
    struct StackNode
    {
        int node;
        bool visited;
    };

    stack<StackNode> stk;
    stk.push(StackNode{1, false});

    int max_size = 1; // At least one node is symmetric

    while (!stk.empty())
    {
        StackNode current = stk.top();
        stk.pop();

        int u = current.node;
        if (u == -1)
            continue;

        if (!current.visited)
        {
            // Post-order: left, right, node
            stk.push(StackNode{u, true});
            if (tree[u].right != -1)
            {
                stk.push(StackNode{tree[u].right, false});
            }
            if (tree[u].left != -1)
            {
                stk.push(StackNode{tree[u].left, false});
            }
        }
        else
        {
            // Compute hashes
            ull left_normal = (tree[u].left != -1) ? normal_hash[tree[u].left] : 0;
            ull left_mirror = (tree[u].left != -1) ? mirror_hash[tree[u].left] : 0;

            ull right_normal = (tree[u].right != -1) ? normal_hash[tree[u].right] : 0;
            ull right_mirror = (tree[u].right != -1) ? mirror_hash[tree[u].right] : 0;

            // Compute normal and mirror hashes
            normal_hash[u] = tree[u].color * P * P + left_normal * P + right_normal;
            mirror_hash[u] = tree[u].color * P * P + right_mirror * P + left_mirror;

            // Compute size
            int left_size = (tree[u].left != -1) ? size_val[tree[u].left] : 0;
            int right_size = (tree[u].right != -1) ? size_val[tree[u].right] : 0;
            size_val[u] = 1 + left_size + right_size;

            // Check symmetry: normal_hash == mirror_hash
            if (normal_hash[u] == mirror_hash[u])
            {
                max_size = max(max_size, size_val[u]);
            }
        }
    }

    cout << max_size;

    // inputFile.close();
    return 0;
}
