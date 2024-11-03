#include <iostream>
#include <vector>
#include <algorithm>

struct Node
{
    int val;
    Node *next;
    Node(int v) : val(v), next(nullptr) {}
};

class Queue
{
public:
    Queue() : first(nullptr), last(nullptr) {}
    ~Queue()
    {
        while (first != nullptr)
        {
            Node *temp = first;
            first = first->next;
            delete temp;
        }
        last = nullptr;
    }

    void enqueue(int val)
    {
        Node *oldlast = last;
        last = new Node(val);
        if (first == nullptr)
        {
            first = last;
        }
        else
        {
            oldlast->next = last;
        }
    }

    int dequeue()
    {
        if (empty())
        {
            return -1;
        }
        int val = first->val;
        Node *oldfirst = first;
        first = first->next;
        if (empty())
        {
            last = nullptr;
        }
        delete oldfirst;
        return val;
    }

    bool empty()
    {
        return first == nullptr;
    }

private:
    Node *first, *last;
};

int main()
{
    int n, m, p;
    std::cin >> n >> m >> p;
    int num_children = n * m;
    Queue q;
    for (int i = 1; i <= num_children; ++i)
    {
        q.enqueue(i);
    }
    int current_jar = 1;
    std::vector<int> result;
    while (!q.empty())
    {
        int child = q.dequeue();
        if (current_jar == n)
        {
            result.push_back(child);
        }
        for (int i = 0; i < p; ++i)
        {
            int move_child = q.dequeue();
            if (move_child != -1)
                q.enqueue(move_child);
        }
        current_jar = current_jar % n + 1;
    }
    std::sort(result.begin(), result.end());
    for (size_t i = 0; i < result.size(); ++i)
    {
        if (i < result.size() - 1)
            std::cout << result[i] << " ";
        else
            std::cout << result[i];
    }
    std::cout << std::endl;
    return 0;
}