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
    if (u == dummyptr)
        return;
    u->size = 1 + u->child[0]->size + u->child[1]->size;
    u->height = 1 + std::max(u->child[0]->height, u->child[1]->height);
    u->sum = u->s + u->child[0]->sum + u->child[1]->sum;
}

// Perform a single rotation on node u.
void rotate(Node *u)
{
    Node *v = u->parent;
    if (v == nullptr || v == dummyptr)
        return;

    int u_is_right_child_of_v = (u == v->child[1]);
    int dir = u_is_right_child_of_v;
    int opp_dir = 1 - dir;

    v->child[dir] = u->child[opp_dir];
    if (u->child[opp_dir] != dummyptr)
        u->child[opp_dir]->parent = v;

    u->child[opp_dir] = v;
    u->parent = v->parent;

    if (v->parent == nullptr || v->parent == dummyptr)
    {
        tree.root = u;
    }
    else
    {
        if (v->parent->child[0] == v)
            v->parent->child[0] = u;
        else
            v->parent->child[1] = u;
    }

    v->parent = u;

    update(v);
    update(u);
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
            if (u->child[0]->child[0]->height >= u->child[0]->child[1]->height)
            {
                // LL Case
                rotate(u->child[0]);
            }
            else
            {
                // LR Case
                rotate(u->child[0]->child[1]);
                rotate(u->child[0]);
            }
        }
        else if (balance < -1)
        {
            if (u->child[1]->child[1]->height >= u->child[1]->child[0]->height)
            {
                // RR Case
                rotate(u->child[1]);
            }
            else
            {
                // RL Case
                rotate(u->child[1]->child[0]);
                rotate(u->child[1]);
            }
        }

        u = u->parent;
    }
}

// Subtask 1: Insert x into the AVL, and maintain the balance.
// Insertion is stable. In other words, the last inserted node should be the last node in in-order traversal among those who have the same value.
void insert(int x)
{
    Node *new_node = new Node{1, 0, x, x, dummyptr, dummyptr, dummyptr};
    new_node->parent = dummyptr;
    new_node->child[0] = dummyptr;
    new_node->child[1] = dummyptr;
    new_node->size = 1;
    new_node->height = 0;
    new_node->sum = x;

    if (tree.root == dummyptr)
    {
        tree.root = new_node;
        // printf("Inserted %d as root\n", x);
    }
    else
    {
        Node *u = tree.root;
        Node *parent = dummyptr;
        int dir = 0;
        while (u != dummyptr)
        {
            parent = u;
            if (x < u->s)
            {
                dir = 0;
                u = u->child[0];
            }
            else
            {
                dir = 1;
                u = u->child[1];
            }
        }
        new_node->parent = parent;
        parent->child[dir] = new_node;
        // printf("Inserted %d as %s child of %d\n", x, dir ? "right" : "left", parent->s);
    }

    Node *current = (tree.root == new_node) ? new_node : new_node->parent;
    while (current != dummyptr)
    {
        update(current);
        int balance = current->child[0]->height - current->child[1]->height;
        // printf("Node %d has balance factor %d\n", current->s, balance);
        if (balance > 1 || balance < -1)
        {
            update_and_balance(current);
        }
        current = current->parent;
    }
}

// Subtask 2: Find x in the AVL.
// If x not found, return dummyptr.
// If there are multiple nodes with node.s==x, return the node with the smallest depth.
Node *find(int x)
{
    Node *u = tree.root;
    while (u != dummyptr)
    {
        if (x < u->s)
        {
            u = u->child[0];
        }
        else if (x > u->s)
        {
            u = u->child[1];
        }
        else
        {
            return u;
        }
    }
    return dummyptr;
}

// Subtask 3: Erase x from the AVL, and maintain the balance.
// If x not found, just do nothing and return.
// If there are multiple nodes with node.s==x, erase the node with the smallest depth.
// If the erased node has two children, replace it with the first node of in-order traversal of its right subtree.
void erase(int x)
{
    // Find the node to erase
    Node *u = find(x);
    if (u == dummyptr)
        return;

    // Node to be deleted
    Node *del = u;

    // If the node has two children, replace it with the first node of in-order traversal of its right subtree.
    if (u->child[0] != dummyptr && u->child[1] != dummyptr)
    {
        Node *succ = u->child[1];
        while (succ->child[0] != dummyptr)
            succ = succ->child[0];

        // Replace u with successor
        u->s = succ->s;

        // Update del to be the successor
        del = succ;
    }

    Node *child = (del->child[0] != dummyptr) ? del->child[0] : del->child[1];

    // Replace del with child
    if (del->parent == dummyptr)
    {
        tree.root = child;
    }
    else
    {
        if (del == del->parent->child[0])
            del->parent->child[0] = child;
        else
            del->parent->child[1] = child;
    }

    if (child != dummyptr)
        child->parent = del->parent;

    // Save the parent to balance
    Node *parent = del->parent;

    // Delete the del node
    del->child[0] = del->child[1] = del->parent = dummyptr;
    delete del;

    // Balance the tree from parent to root
    while (parent != dummyptr)
    {
        update(parent);

        int balance = parent->child[0]->height - parent->child[1]->height;

        if (balance > 1 || balance < -1)
        {
            update_and_balance(parent);
        }
        parent = parent->parent;
    }
}

// Subtask 4: Query the k-th node in the AVL.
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
    return -1; // Invalid k
}

// Subtask 5: Return the minimum ans, as described in problem statement.
int ans(int k)
{
    if (tree.root == dummyptr)
    {
        return 0;
    }

    long long total_sum = tree.root->sum;
    long long target_sum = (total_sum + k) / (k + 1);
    long long prefix_sum = 0;
    int t = 0;
    Node *u = tree.root;

    while (u != dummyptr)
    {
        if (u->child[0]->sum + prefix_sum >= target_sum)
        {
            u = u->child[0];
        }
        else if (u->child[0]->sum + u->s + prefix_sum >= target_sum)
        {
            prefix_sum += u->child[0]->sum + u->s;
            t += u->child[0]->size + 1;
            break;
        }
        else
        {
            prefix_sum += u->child[0]->sum + u->s;
            t += u->child[0]->size + 1;
            u = u->child[1];
        }
    }

    if (u == dummyptr)
    {
        t = tree.root->size;
        prefix_sum = total_sum;
    }

    long long expr = (long long)k * prefix_sum - (total_sum - prefix_sum);

    if (expr < 0)
    {
        return -1;
    }

    return expr;
}

// Print the pre-order of AVL to check whether you maintain the tree structure correctly.
void preorder(Node *u)
{
    if (u == dummyptr)
        return;
    printf("%d %d %d %d\n", u->s, (u->parent != dummyptr) ? u->parent->s : 0,
           (u->child[0] != dummyptr) ? u->child[0]->s : 0,
           (u->child[1] != dummyptr) ? u->child[1]->s : 0);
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
            if (x < 1 || x > tree.root->size)
                printf("Invalid query!\n");
            else
                printf("%d\n", kth(x));
            break;
        case 5:
            if (tree.root->size == 0)
                printf("Invalid query!\n");
            else
                printf("%d\n", ans(x));
            break;
        }
    }
    return 0;
}