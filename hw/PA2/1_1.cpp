#include <bits/stdc++.h>
using namespace std;

// Structure to represent a node in the binary tree
struct Node
{
    int color;
    int left;
    int right;
};

using ull = unsigned long long;

// Constants for hash calculation
const ull P1 = 1000000003;
const ull P2 = 10000000033;
const ull MOD = 10e9 + 7;

// Function to combine two hash values
ull combine_hash(ull a, ull b)
{
    ull res = a + b;
    if (res >= MOD)
        res -= MOD;
    return res;
}

// Function to multiply two numbers modulo MOD
ull multiply_mod(ull a, ull b)
{
    ull res = a * b;
    res = (res >> 61) + (res & MOD);
    if (res >= MOD)
        res -= MOD;
    return res;
}

// Structure for stack-based tree traversal
struct StackNode
{
    int node;
    bool visited;
};
stack<StackNode> stk;

int main()
{
    int n;
    cin >> n;

    // Vector to store the nodes of the tree
    vector<Node> tree(n + 1);

    // Read the color of each node
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &tree[i].color);
    }
    // Read the left and right child of each node
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d %d", &tree[i].left, &tree[i].right);
    }

    // Vector to store the hash values of the subtrees
    vector<ull> normal_hash(n + 1, 0);

    // Vector to store the mirror hash values of the subtrees
    vector<ull> mirror_hash(n + 1, 0);

    // Vector to store the sizes of the subtrees
    vector<int> size_val(n + 1, 0);

    // Start the traversal from the root (node 1)
    stk.push(StackNode{1, false});
    int max_size = 1; // Initialize max_size to 1 (a single node is symmetric)

    // Main loop for tree traversal
    while (!stk.empty())
    {
        StackNode current = stk.top();
        stk.pop();
        int u = current.node;
        if (u == -1)
            continue;

        if (!current.visited)
        {
            // If not visited, push it back to stack as visited
            stk.push(StackNode{u, true});
            // Push right child to stack (if exists)
            if (tree[u].right != -1)
            {
                stk.push(StackNode{tree[u].right, false});
            }
            // Push left child to stack (if exists)
            if (tree[u].left != -1)
            {
                stk.push(StackNode{tree[u].left, false});
            }
        }
        else
        {
            // Calculate hashes for left and right subtrees
            ull left_normal = (tree[u].left != -1) ? normal_hash[tree[u].left] : 0;
            ull left_mirror = (tree[u].left != -1) ? mirror_hash[tree[u].left] : 0;
            ull right_normal = (tree[u].right != -1) ? normal_hash[tree[u].right] : 0;
            ull right_mirror = (tree[u].right != -1) ? mirror_hash[tree[u].right] : 0;

            // Calculate normal hash for current node
            normal_hash[u] = combine_hash(multiply_mod(tree[u].color, P1),
                                          combine_hash(multiply_mod(left_normal, P2), right_normal));
            // Calculate mirror hash for current node
            mirror_hash[u] = combine_hash(multiply_mod(tree[u].color, P1),
                                          combine_hash(multiply_mod(right_mirror, P2), left_mirror));

            // Calculate size of current subtree
            int left_size = (tree[u].left != -1) ? size_val[tree[u].left] : 0;
            int right_size = (tree[u].right != -1) ? size_val[tree[u].right] : 0;
            size_val[u] = 1 + left_size + right_size;

            // Check if current subtree is symmetric
            if (normal_hash[u] == mirror_hash[u])
            {
                max_size = max(max_size, size_val[u]);
            }
        }
    }

    // Output the size of the largest symmetric subtree
    cout << max_size << endl;

    return 0;
}
