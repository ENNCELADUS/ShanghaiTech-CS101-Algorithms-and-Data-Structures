#include <bits/stdc++.h>
using namespace std;

struct Node
{
    int color;
    int left;
    int right;
};

using ull = unsigned long long;

const ull P1 = 1000000003;
const ull P2 = 10000000033;
const ull MOD = 10e9 + 7;

ull combine_hash(ull a, ull b)
{
    ull res = a + b;
    if (res >= MOD)
        res -= MOD;
    return res;
}

ull multiply_mod(ull a, ull b)
{
    ull res = a * b;
    res = (res >> 61) + (res & MOD);
    if (res >= MOD)
        res -= MOD;
    return res;
}

struct StackNode
{
    int node;
    bool visited;
};
stack<StackNode> stk;

int main()
{
    // std::ifstream inputFile("sample2.in");
    // if (!inputFile)
    // {
    //     std::cerr << "Unable to open file sample2.in";
    //     return 1; // Return an error code
    // }

    int n;
    cin >> n;

    /**
     * @brief Vector to store the nodes of the tree.
     * Each node contains its color and indices of its left and right children.
     */
    vector<Node> tree(n + 1);

    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &tree[i].color);
    }
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d %d", &tree[i].left, &tree[i].right);
    }

    /**
     * @brief Vector to store the hash values of the subtrees.
     * hash_val[i] stores the hash value of the subtree rooted at node i.
     */
    vector<ull> normal_hash(n + 1, 0);

    /**
     * @brief Vector to store the mirror hash values of the subtrees.
     * mirror_hash_val[i] stores the mirror hash value of the subtree rooted at node i.
     */
    vector<ull> mirror_hash(n + 1, 0);

    /**
     * @brief Vector to store the sizes of the subtrees.
     * size_val[i] stores the size of the subtree rooted at node i.
     */
    vector<int> size_val(n + 1, 0);

    stk.push(StackNode{1, false});
    int max_size = 1;

    while (!stk.empty())
    {
        StackNode current = stk.top();
        stk.pop();
        int u = current.node;
        if (u == -1)
            continue;

        if (!current.visited)
        {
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
            ull left_normal = (tree[u].left != -1) ? normal_hash[tree[u].left] : 0;
            ull left_mirror = (tree[u].left != -1) ? mirror_hash[tree[u].left] : 0;
            ull right_normal = (tree[u].right != -1) ? normal_hash[tree[u].right] : 0;
            ull right_mirror = (tree[u].right != -1) ? mirror_hash[tree[u].right] : 0;

            normal_hash[u] = combine_hash(multiply_mod(tree[u].color, P1),
                                          combine_hash(multiply_mod(left_normal, P2), right_normal));
            mirror_hash[u] = combine_hash(multiply_mod(tree[u].color, P1),
                                          combine_hash(multiply_mod(right_mirror, P2), left_mirror));

            int left_size = (tree[u].left != -1) ? size_val[tree[u].left] : 0;
            int right_size = (tree[u].right != -1) ? size_val[tree[u].right] : 0;
            size_val[u] = 1 + left_size + right_size;

            if (normal_hash[u] == mirror_hash[u])
            {
                max_size = max(max_size, size_val[u]);
            }
        }
    }

    cout << max_size << endl;

    // inputFile.close();

    return 0;
}