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

// Perform a single rotation on node u.
void rotate(Node *u)
{
    Node *v = u->parent;
    int u_is_right_child_of_v = (u == v->child[1]);
    // Move u's opposite child into v
    v->child[u_is_right_child_of_v] = u->child[!u_is_right_child_of_v];
    if (u->child[!u_is_right_child_of_v] != dummyptr)
        u->child[!u_is_right_child_of_v]->parent = v;

    // Move v into u's opposite child
    u->child[!u_is_right_child_of_v] = v;

    // Adjust parents
    u->parent = v->parent;
    if (v->parent != dummyptr)
    {
        int v_is_right_child_of_parent = (v == v->parent->child[1]);
        v->parent->child[v_is_right_child_of_parent] = u;
    }
    v->parent = u;

    update(v);
    update(u);

    if (u->parent == dummyptr)
        tree.root = u;
}

// Check and correct imbalances from u to root.
// If an imbalance is Case 1 (LL or RR), Perform the single rotation once.
// If an imbalance is Case 2 (LR or RL), Perform the single rotation twice.
// If an imbalance is Case 3 (L- or R-), Perform the single rotation once.
void update_and_balance(Node *u)
{
    while (u != dummyptr)
    {
        update(u);
        int balance = u->child[0]->height - u->child[1]->height;

        if (balance > 1)
        {
            // Left heavy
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
            // Right heavy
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

// Subtask 1: Insert x into the AVL, and maintain the balance.
// Insertion is stable. In other words, the last inserted node should be the last node in in-order traversal among those who have the same value.
void insert(int x)
{
    Node *u = tree.root;
    Node *p = dummyptr;
    // Find position
    while (u != dummyptr)
    {
        p = u;
        if (x < u->s)
        {
            u = u->child[0];
        }
        else
        {
            // Equal or greater goes to right to maintain stable insertion order
            u = u->child[1];
        }
    }

    // Create new node
    Node *new_node = new Node{1, 1, x, x, p, dummyptr, dummyptr};
    if (p == dummyptr)
    {
        tree.root = new_node;
    }
    else
    {
        if (x < p->s)
        {
            p->child[0] = new_node;
        }
        else
        {
            p->child[1] = new_node;
        }
    }

    // Rebalance
    update_and_balance(p == dummyptr ? new_node : p);
}

// Subtask 2: Find x in the AVL.
// If x not found, return dummyptr.
// If there are multiple nodes with node.s==x, return the node with the smallest depth.
Node *find(int x)
{
    Node *u = tree.root;
    Node *ans = dummyptr;
    while (u != dummyptr)
    {
        if (u->s == x)
        {
            // The first time we find x, that's the highest node with that value (smallest depth)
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

// Subtask 3: Erase x from the AVL, and maintain the balance.
// If x not found, just do nothing and return.
// If there are multiple nodes with node.s==x, erase the node with the smallest depth.
// If the erased node has two children, replace it with the first node of in-order traversal of its right subtree.
void erase(int x)
{
    Node *u = find(x);
    if (u == dummyptr)
        return; // Not found
    Node *p = u->parent;

    // If two children, swap with successor (first node in right subtree)
    if (u->child[0] != dummyptr && u->child[1] != dummyptr)
    {
        while (u->child[1]->child[0] != dummyptr)
            u->child[1] = u->child[1]->child[0];
        Node *nxt = u->child[1];
        // Swap values
        int temp = u->s;
        u->s = nxt->s;
        nxt->s = temp;
        // Also we need to rebalance from nxt's parent after removal
        u = nxt;
        p = u->parent;
    }

    // Now u has at most one child
    Node *child = (u->child[0] != dummyptr) ? u->child[0] : u->child[1];
    // Replace u with child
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

// Subtask 4: Query the k-th node in the AVL.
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
    // Should not reach here if k is valid
    return -1;
}

// Subtask 5: Return the minimum ans, as described in problem statement.
int ans(int k)
{
    Node *root = tree.root;
    int m = root->size;
    if (m == 0)
        return 0; // no elements, invalid but as per problem we handle outside

    int sum_all = root->sum;
    // We want prefix_sum[t] >= ceil(sum_all/(k+1.0))
    // To avoid floating, just use integer division carefully:
    int divisor = k + 1;
    int target = (sum_all + divisor - 1) / divisor; // ceiling division

    // Find smallest t with prefix_sum[t] >= target
    // We'll do a search down the tree:
    Node *u = root;
    int prefix_count = 0; // how many elements we've passed
    int prefix_sum = 0;   // sum of those elements
    int t = m;            // default t = m if not found smaller

    while (u != dummyptr)
    {
        int left_sum = u->child[0]->sum;
        int left_size = u->child[0]->size;
        if (prefix_sum + left_sum >= target)
        {
            // need to go left
            u = u->child[0];
        }
        else if (prefix_sum + left_sum + u->s >= target)
        {
            // t found at this node
            t = prefix_count + left_size + 1;
            break;
        }
        else
        {
            // go right
            prefix_sum += (left_sum + u->s);
            prefix_count += (left_size + 1);
            u = u->child[1];
        }
    }

    // If we didn't break, t = m or determined by loop.
    // Now compute difference(t) = (k+1)*prefix_sum[t] - sum_all
    // We need prefix_sum[t]. Let's find prefix_sum[t] now that we know t.
    // If we found t in the loop above, we already have t.
    // But we need prefix_sum[t]. Let's get it similarly:

    // To get prefix_sum[t], we do another traversal:
    int T = t;
    u = root;
    prefix_count = 0;
    prefix_sum = 0;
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
            prefix_sum += left_sum + u->s;
            prefix_count += left_size + 1;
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
#ifndef ONLINE_JUDGE
    freopen("avl.in", "r", stdin);
    freopen("avl.out", "w", stdout);
#endif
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
