#include <bits/stdc++.h>
using namespace std;

struct Node
{
    int value;
    int index;
};

int main()
{
    int n;
    cin >> n;

    vector<int> postOrder(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &postOrder[i]);
    }

    /**
     * @brief Store the parent nodes of each node in the post-order traversal.
     */
    vector<int> parent(n + 1, -1);

    /**
     * @brief Stack to keep track of potential parent nodes
     */
    stack<Node> stk;

    int upperBound = INT_MAX;
    bool valid = true;

    for (int i = n; i >= 1; --i)
    {
        int curr = postOrder[i];
        if (curr > upperBound)
        {
            valid = false;
            break;
        }

        int lastIndex = -1;
        while (!stk.empty() && stk.top().value > curr)
        {
            upperBound = stk.top().value;
            lastIndex = stk.top().index;
            stk.pop();
        }

        if (!stk.empty())
        {
            parent[i] = stk.top().index;
        }
        if (lastIndex != -1)
        {
            parent[i] = lastIndex;
        }

        stk.push({curr, i});
    }

    if (!valid)
    {
        cout << "Not exist\n";
        return 0;
    }

    int rootCount = 0;
    for (int i = 1; i <= n; i++)
    {
        if (parent[i] == -1)
        {
            rootCount++;
        }
    }

    if (rootCount != 1 || parent[n] != -1)
    {
        cout << "Not exist\n";
        return 0;
    }

    for (int i = 1; i < n; i++)
    {
        cout << parent[i];
        if (i < n - 1)
        {
            cout << ' ';
        }
    }
    cout << endl;

    return 0;
}