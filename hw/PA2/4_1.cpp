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

// Rotate Left Rotation on node u
void rotate_left(Node *u)
{
    // printf("Performing Left Rotation on Node %d\n", u->s);
    Node *v = u->child[1];
    u->child[1] = v->child[0];
    if (v->child[0] != dummyptr)
        v->child[0]->parent = u;
    v->child[0] = u;
    v->parent = u->parent;
    if (u->parent == nullptr || u->parent == dummyptr)
        tree.root = v;
    else
    {
        if (u->parent->child[0] == u)
            u->parent->child[0] = v;
        else
            u->parent->child[1] = v;
    }
    u->parent = v;
    update(u);
    update(v);
}

// Rotate Right Rotation on node u
void rotate_right(Node *u)
{
    // printf("Performing Right Rotation on Node %d\n", u->s);
    Node *v = u->child[0];
    u->child[0] = v->child[1];
    if (v->child[1] != dummyptr)
        v->child[1]->parent = u;
    v->child[1] = u;
    v->parent = u->parent;
    if (u->parent == nullptr || u->parent == dummyptr)
        tree.root = v;
    else
    {
        if (u->parent->child[0] == u)
            u->parent->child[0] = v;
        else
            u->parent->child[1] = v;
    }
    u->parent = v;
    update(u);
    update(v);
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
        if (balance > 1 || balance < -1)
        {
            if (balance > 1)
            {
                int child_balance = u->child[0]->child[0]->height - u->child[0]->child[1]->height;
                if (child_balance >= 0)
                { // LL Case
                    // printf("Detected LL case at Node %d\n", u->s);
                    rotate_right(u);
                }
                else
                { // LR Case
                    // printf("Detected LR case at Node %d\n", u->s);
                    rotate_left(u->child[0]);
                    rotate_right(u);
                }
            }
            else
            {
                int child_balance = u->child[1]->child[0]->height - u->child[1]->child[1]->height;
                if (child_balance <= 0)
                { // RR Case
                    // printf("Detected RR case at Node %d\n", u->s);
                    rotate_left(u);
                }
                else
                { // RL Case
                    // printf("Detected RL case at Node %d\n", u->s);
                    rotate_right(u->child[1]);
                    rotate_left(u);
                }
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
    Node *result = dummyptr;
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
            result = u;
            u = u->child[0];
        }
    }
    return result;
}

// Subtask 3: Erase x from the AVL, and maintain the balance.
// If x not found, just do nothing and return.
// If there are multiple nodes with node.s==x, erase the node with the smallest depth.
// If the erased node has two children, replace it with the first node of in-order traversal of its right subtree.
void erase(int x)
{
    Node *target = find(x);
    if (target == dummyptr)
        return;

    // Case 1: Node has at most one child
    if (target->child[0] == dummyptr || target->child[1] == dummyptr)
    {
        Node *child = (target->child[0] != dummyptr) ? target->child[0] : target->child[1];
        if (target->parent == dummyptr)
        {
            tree.root = child;
            child->parent = dummyptr;
        }
        else
        {
            if (target->parent->child[0] == target)
                target->parent->child[0] = child;
            else
                target->parent->child[1] = child;
            child->parent = target->parent;
        }
        delete target;
        Node *current = (child->parent != dummyptr) ? child->parent : tree.root;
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
    else
    { // Case 2: Node has two children
        Node *successor = target->child[1];
        while (successor->child[0] != dummyptr)
            successor = successor->child[0];
        target->s = successor->s;
        target->sum = successor->sum;
        Node *child = (successor->child[0] != dummyptr) ? successor->child[0] : successor->child[1];
        if (successor->parent == target)
        {
            target->child[1] = child;
            child->parent = target;
        }
        else
        {
            if (successor->parent->child[0] == successor)
                successor->parent->child[0] = child;
            else
                successor->parent->child[1] = child;
            child->parent = successor->parent;
        }
        delete successor;
        Node *current = child->parent;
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
