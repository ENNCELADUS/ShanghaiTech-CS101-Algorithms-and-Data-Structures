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

/**
 * @brief Vector to store the nodes of the tree.
 * Each node contains its color and indices of its left and right children.
 */
vector<Node> tree;

/**
 * @brief Vector to store the hash values of the subtrees.
 * hash_val[i] stores the hash value of the subtree rooted at node i.
 */
vector<ull> hash_val;

/**
 * @brief Vector to store the mirror hash values of the subtrees.
 * mirror_hash_val[i] stores the mirror hash value of the subtree rooted at node i.
 */
vector<ull> mirror_hash_val;

/**
 * @brief Vector to store the sizes of the subtrees.
 * size_val[i] stores the size of the subtree rooted at node i.
 */
vector<int> size_val;

int main()
{
    int n;
    scanf("%d", &n);
    tree.resize(n + 1);

    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &tree[i].color);
    }
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d %d", &tree[i].left, &tree[i].right);
    }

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
