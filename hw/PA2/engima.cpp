#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;

struct Node
{
    int color;
    int left;
    int right;
};

struct StackNode
{
    int node;
    bool processed;
};

// Define constants for hashing
const ull P = 1000003;
const ull Q = 1000033;

// Declare vectors globally
vector<Node> tree;
vector<ull> hash_val;
vector<ull> mirror_hash_val;
vector<int> size_val;

int main()
{
    int n;
    // Read the number of nodes
    scanf("%d", &n);

    // Initialize tree with 1-based indexing
    tree.resize(n + 1);

    // Read colors of the nodes
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &tree[i].color);
    }

    // Read children of each node
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d %d", &tree[i].left, &tree[i].right);
    }

    // Initialize hash, mirror_hash, and size arrays
    hash_val.resize(n + 1, 0);
    mirror_hash_val.resize(n + 1, 0);
    size_val.resize(n + 1, 0);

    // Initialize stack for iterative post-order traversal
    vector<StackNode> stack;
    stack.push_back(StackNode{1, false});

    // Initialize maximum size
    int max_size = 0;

    while (!stack.empty())
    {
        StackNode current = stack.back();
        stack.pop_back();

        int u = current.node;
        if (!current.processed)
        {
            // Push the node back as processed
            stack.push_back(StackNode{u, true});
            // Push right and left children
            // Push right first so that left is processed first
            if (tree[u].right != -1)
            {
                stack.push_back(StackNode{tree[u].right, false});
            }
            if (tree[u].left != -1)
            {
                stack.push_back(StackNode{tree[u].left, false});
            }
        }
        else
        {
            // Now process the node
            // Get left child
            int left = tree[u].left;
            ull left_hash = 0;
            int left_size = 0;
            if (left != -1)
            {
                left_hash = hash_val[left];
                left_size = size_val[left];
            }
            // Get right child
            int right = tree[u].right;
            ull right_hash = 0;
            int right_size = 0;
            if (right != -1)
            {
                right_hash = hash_val[right];
                right_size = size_val[right];
            }
            // Compute hash and mirror_hash
            ull current_hash = (ull)(tree[u].color) + P * left_hash + Q * right_hash;
            ull current_mirror_hash = (ull)(tree[u].color) + P * right_hash + Q * left_hash;
            hash_val[u] = current_hash;
            mirror_hash_val[u] = current_mirror_hash;
            // Compute size
            int current_size = 1 + left_size + right_size;
            size_val[u] = current_size;
            // Check symmetry
            if (current_hash == current_mirror_hash)
            {
                if (current_size > max_size)
                {
                    max_size = current_size;
                }
            }
        }
    }

    printf("%d", max_size);

    return 0;
}
