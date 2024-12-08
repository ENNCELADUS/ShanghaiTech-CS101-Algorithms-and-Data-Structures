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
    if (v == dummyptr)
        return; // Cannot rotate the dummy root.

    // Determine if u is a right child of v
    int u_is_right_child_of_v = (u == v->child[1]);

    if (u_is_right_child_of_v)
    {
        // Perform Left Rotation
        printf("Performing Left Rotation on Node %d\n", v->s);
        v->child[1] = u->child[0];
        if (u->child[0] != dummyptr)
            u->child[0]->parent = v;

        u->child[0] = v;
        u->parent = v->parent;

        if (v->parent != dummyptr)
        {
            if (v == v->parent->child[0])
                v->parent->child[0] = u;
            else
                v->parent->child[1] = u;
        }
        else
        {
            tree.root = u;
        }
        v->parent = u;

        // Update heights and sizes
        update(v);
        update(u);
    }
    else
    {
        // Perform Right Rotation
        printf("Performing Right Rotation on Node %d\n", v->s);
        v->child[0] = u->child[1];
        if (u->child[1] != dummyptr)
            u->child[1]->parent = v;

        u->child[1] = v;
        u->parent = v->parent;

        if (v->parent != dummyptr)
        {
            if (v == v->parent->child[0])
                v->parent->child[0] = u;
            else
                v->parent->child[1] = u;
        }
        else
        {
            tree.root = u;
        }
        v->parent = u;

        // Update heights and sizes
        update(v);
        update(u);
    }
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

        printf("Node %d has balance factor %d\n", u->s, balance);

        if (balance > 1)
        {
            // Left heavy
            Node *l = u->child[0];
            int lbalance = l->child[0]->height - l->child[1]->height;
            printf("Node %d is Left Heavy. Child %d has balance factor %d\n", u->s, l->s, lbalance);
            if (lbalance >= 0)
            {
                // LL case
                printf("Detected LL case at Node %d\n", u->s);
                rotate(l);
            }
            else
            {
                // LR case
                printf("Detected LR case at Node %d\n", u->s);
                rotate(l->child[1]); // First rotate left on left child's right child
                rotate(u);           // Then rotate right on left child
            }
        }
        else if (balance < -1)
        {
            // Right heavy
            Node *r = u->child[1];
            int rbalance = r->child[0]->height - r->child[1]->height;
            printf("Node %d is Right Heavy. Child %d has balance factor %d\n", u->s, r->s, rbalance);
            if (rbalance <= 0)
            {
                // RR case
                printf("Detected RR case at Node %d\n", u->s);
                rotate(r);
            }
            else
            {
                // RL case
                printf("Detected RL case at Node %d\n", u->s);
                rotate(r->child[0]); // First rotate right on right child's left child
                rotate(u);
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
    // Find position to insert
    while (u != dummyptr)
    {
        p = u;
        if (x < u->s)
            u = u->child[0];
        else
            u = u->child[1];
    }

    // Create new node with height 0
    Node *new_node = new Node{1, 0, x, x, p, dummyptr, dummyptr};
    if (p == dummyptr)
    {
        tree.root = new_node;
        printf("Inserted %d as root\n", x);
    }
    else
    {
        if (x < p->s)
        {
            p->child[0] = new_node;
            printf("Inserted %d as left child of %d\n", x, p->s);
        }
        else
        {
            p->child[1] = new_node;
            printf("Inserted %d as right child of %d\n", x, p->s);
        }
    }

    // Rebalance the tree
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
            ans = u;
            printf("Found node %d\n", x);
            break; // Found the shallowest occurrence
        }
        else if (x < u->s)
            u = u->child[0];
        else
            u = u->child[1];
    }
    if (ans == dummyptr)
        printf("Node %d not found\n", x);
    return ans;
}

// Helper to find the minimum node in a subtree.
Node *subtree_min(Node *u)
{
    while (u->child[0] != dummyptr)
        u = u->child[0];
    return u;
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

    if (u->child[0] != dummyptr && u->child[1] != dummyptr)
    {
        // Node has two children, find successor
        Node *nxt = subtree_min(u->child[1]);
        printf("Swapping node %d with successor node %d\n", u->s, nxt->s);
        // Swap values
        u->s = nxt->s;
        // Now delete nxt
        u = nxt;
        p = u->parent;
    }

    // Now u has at most one child
    Node *child = (u->child[0] != dummyptr) ? u->child[0] : u->child[1];
    if (p != dummyptr)
    {
        if (u == p->child[0])
        {
            p->child[0] = child;
            printf("Replaced node %d with its left child %d\n", u->s, (child != dummyptr) ? child->s : 0);
        }

        else
        {
            p->child[1] = child;
            printf("Replaced node %d with its right child %d\n", u->s, (child != dummyptr) ? child->s : 0);
        }
    }
    else
    {
        tree.root = child;
        printf("Replaced root with %d\n", (child != dummyptr) ? child->s : 0);
    }
    if (child != dummyptr)
        child->parent = p;

    // Disconnect the node
    u->child[0] = u->child[1] = dummyptr;
    printf("Deleted node %d\n", u->s);
    delete u;

    // Rebalance the tree
    update_and_balance(p);
}

// Find the k-th smallest element in the AVL.
int kth(int k)
{
    Node *u = tree.root;
    while (u != dummyptr)
    {
        int left_size = u->child[0]->size;
        if (k == left_size + 1)
            return u->s;
        else if (k <= left_size)
            u = u->child[0];
        else
        {
            k -= left_size + 1;
            u = u->child[1];
        }
    }
    return -1; // Should not happen if k is valid
}

// ans(k): Find the minimum ans as described in the problem statement.
int ans(int k)
{
    Node *root = tree.root;
    if (root->size == 0)
        return 0; // No elements

    int m = root->size;
    int sum_all = root->sum;
    int divisor = k + 1;
    // Ceiling division to avoid floating point
    int target = (sum_all + divisor - 1) / divisor;

    // Find the smallest t with prefix_sum[t] >= target
    Node *u = root;
    int prefix_count = 0;
    int prefix_sum = 0;
    int t = m; // Default t = m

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
            prefix_sum += left_sum + u->s;
            prefix_count += left_size + 1;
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
