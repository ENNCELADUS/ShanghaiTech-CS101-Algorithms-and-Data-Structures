#include <algorithm>
#include <cstdio>

// The struct for nodes in AVL.
struct Node
{
    int size, height;
    int s, sum;
    Node *parent, *child[2];
    ~Node();
} dummy{0, -1, 0, 0, nullptr, nullptr, nullptr};

// We can handle fewer boundary conditions if we implement AVL with a dummy node.
Node *dummyptr = &dummy;

// Node destructor.
Node::~Node()
{
    if (this == dummyptr)
        return;
    if (child[0] != dummyptr)
        delete child[0];
    if (child[1] != dummyptr)
        delete child[1];
}

// The struct for an AVL tree.
struct Tree
{
    Node *root;
    ~Tree()
    {
        if (root != dummyptr)
            delete root;
    }
} tree{dummyptr};

// Update size, height and sum of node u.
void update(Node *u)
{
    u->size = 1 + u->child[0]->size + u->child[1]->size;
    u->height = 1 + std::max(u->child[0]->height, u->child[1]->height);
    u->sum = u->s + u->child[0]->sum + u->child[1]->sum;
}

// Single rotation on node u around its parent v.
// After rotation, u moves up in place of v.
void rotate(Node *u)
{
    Node *v = u->parent;
    int u_is_right_child_of_v = (u == v->child[1]);

    // Move u's opposite subtree to v
    v->child[u_is_right_child_of_v] = u->child[!u_is_right_child_of_v];
    if (u->child[!u_is_right_child_of_v] != dummyptr)
        u->child[!u_is_right_child_of_v]->parent = v;

    u->child[!u_is_right_child_of_v] = v;
    u->parent = v->parent;
    if (v->parent != dummyptr)
    {
        int v_is_right_child = (v == v->parent->child[1]);
        v->parent->child[v_is_right_child] = u;
    }
    else
    {
        tree.root = u;
    }
    v->parent = u;

    update(v);
    update(u);
}

// Update and balance from u to the root.
// Check balance factors and do rotations if needed.
void update_and_balance(Node *u)
{
    while (u != dummyptr)
    {
        update(u);
        int balance = u->child[0]->height - u->child[1]->height;

        if (balance > 1)
        {
            Node *l = u->child[0];
            int lbalance = l->child[0]->height - l->child[1]->height;
            if (lbalance >= 0)
            {
                // LL case
                rotate(l);
            }
            else
            {
                // LR case
                rotate(l->child[1]);
                rotate(l);
            }
        }
        else if (balance < -1)
        {
            Node *r = u->child[1];
            int rbalance = r->child[0]->height - r->child[1]->height;
            if (rbalance <= 0)
            {
                // RR case
                rotate(r);
            }
            else
            {
                // RL case
                rotate(r->child[0]);
                rotate(r);
            }
        }

        u = u->parent;
    }
}

// Insert x into the AVL. Stable insertion: duplicates go to the right.
void insert(int x)
{
    Node *u = tree.root;
    Node *p = dummyptr;
    while (u != dummyptr)
    {
        p = u;
        if (x < u->s)
            u = u->child[0];
        else
            u = u->child[1];
    }

    Node *new_node = new Node{1, 0, x, x, p, dummyptr, dummyptr};
    if (p == dummyptr)
    {
        tree.root = new_node;
    }
    else
    {
        if (x < p->s)
            p->child[0] = new_node;
        else
            p->child[1] = new_node;
    }

    update_and_balance(p == dummyptr ? new_node : p);
}

// Find x in the AVL. If multiple same values, return the shallowest one.
Node *find(int x)
{
    Node *u = tree.root;
    Node *ans = dummyptr;
    while (u != dummyptr)
    {
        if (u->s == x)
        {
            ans = u;
            break;
        }
        else if (x < u->s)
        {
            u = u->child[0];
        }
        else
        {
            u = u->child[1];
        }
    }
    return ans;
}

// Find the minimum node in a subtree.
Node *subtree_min(Node *u)
{
    while (u->child[0] != dummyptr)
        u = u->child[0];
    return u;
}

// Erase x from the AVL. If multiple, erase the shallowest one.
// If not found, do nothing.
void erase(int x)
{
    Node *u = find(x);
    if (u == dummyptr)
        return;

    Node *p = u->parent;
    if (u->child[0] != dummyptr && u->child[1] != dummyptr)
    {
        // Two children, swap with successor
        Node *nxt = subtree_min(u->child[1]);
        // Swap values
        int temp = u->s;
        u->s = nxt->s;
        nxt->s = temp;
        u = nxt;
        p = u->parent;
    }

    // Now u has at most one child
    Node *child = (u->child[0] != dummyptr) ? u->child[0] : u->child[1];
    if (p != dummyptr)
    {
        int u_is_right = (u == p->child[1]);
        p->child[u_is_right] = child;
    }
    else
    {
        tree.root = child;
    }
    if (child != dummyptr)
        child->parent = p;

    u->child[0] = u->child[1] = dummyptr;
    delete u;

    update_and_balance(p);
}

// kth: find the k-th smallest element in the AVL.
int kth(int k)
{
    Node *u = tree.root;
    while (u != dummyptr)
    {
        int left_size = u->child[0]->size;
        if (k == left_size + 1)
        {
            return u->s;
        }
        else if (k <= left_size)
        {
            u = u->child[0];
        }
        else
        {
            k = k - left_size - 1;
            u = u->child[1];
        }
    }
    return -1; // Should not happen if k is valid.
}

// ans(k): Find the minimum ans as described in the statement.
int ans(int k)
{
    Node *root = tree.root;
    int m = root->size;
    int sum_all = root->sum;
    int divisor = k + 1;
    int target = (sum_all + divisor - 1) / divisor; // ceiling division

    // Find smallest t with prefix_sum[t] >= target
    Node *u = root;
    int prefix_count = 0;
    int prefix_sum = 0;
    int t = m;

    while (u != dummyptr)
    {
        int left_sum = u->child[0]->sum;
        int left_size = u->child[0]->size;
        if (prefix_sum + left_sum >= target)
        {
            u = u->child[0];
        }
        else if (prefix_sum + left_sum + u->s >= target)
        {
            t = prefix_count + left_size + 1;
            break;
        }
        else
        {
            prefix_sum += (left_sum + u->s);
            prefix_count += (left_size + 1);
            u = u->child[1];
        }
    }

    // Compute prefix_sum[t]
    u = root;
    prefix_count = 0;
    prefix_sum = 0;
    int T = t;
    while (u != dummyptr)
    {
        int left_size = u->child[0]->size;
        int left_sum = u->child[0]->sum;
        if (T <= prefix_count + left_size)
        {
            u = u->child[0];
        }
        else if (T == prefix_count + left_size + 1)
        {
            prefix_sum += left_sum + u->s;
            break;
        }
        else
        {
            prefix_sum += (left_sum + u->s);
            prefix_count += (left_size + 1);
            u = u->child[1];
        }
    }

    int difference = (k + 1) * prefix_sum - sum_all;
    return difference;
}

// Print the pre-order of AVL to check whether you maintain the tree structure correctly.
void preorder(Node *u)
{
    if (u == dummyptr)
        return;
    printf("%d %d %d %d\n", u->s, u->parent->s, u->child[0]->s, u->child[1]->s);
    preorder(u->child[0]);
    preorder(u->child[1]);
}

// YOU DON'T NEED AND SHOULD NOT MODIFY main()!
int main()
{
    // #ifndef ONLINE_JUDGE
    //     freopen("avl.in", "r", stdin);
    //     freopen("avl.out", "w", stdout);
    // #endif
    int n, opt;
    int x;
    Node *u;
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d %d", &opt, &x);
        printf("----------#%d: %d %d----------\n", i, opt, x);
        switch (opt)
        {
        case 1:
            insert(x);
            preorder(tree.root);
            break;
        case 2:
            u = find(x);
            if (u == dummyptr)
                printf("Not found!\n");
            else
                printf("%d\n", u->height);
            break;
        case 3:
            erase(x);
            preorder(tree.root);
            break;
        case 4:
            if (x < 1 or x > tree.root->size)
                printf("Invalid query!\n");
            else
                printf("%d\n", kth(x));
            break;
        case 5:
            if (tree.root->size == 0)
                printf("Invalid query!\n");
            else
                printf("%d\n", ans(x));
        }
    }
    return 0;
}
