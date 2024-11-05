#include <iostream>
#include <cstdio>
#include <vector>
#include <unordered_set>
#include <queue>
#include <cmath>
using namespace std;

const int MAXN = 200005;
const int MAX_MONSTERS = 400005;

int n;
vector<int> set_size;
vector<int> login_time;
vector<int> logout_time;
vector<vector<int>> player_monsters;
vector<int> ans;
int current_set_size = 0;
bool monster_present[MAX_MONSTERS];
int st[4 * MAXN]; // Segment tree

struct Event
{
    int type;             // 1 for login, 2 for logout
    int player_id;        // Assigned during processing
    vector<int> monsters; // Only for login events
};

vector<Event> events;
queue<int> online_players;

void build(int node, int l, int r)
{
    if (l == r)
    {
        st[node] = set_size[l];
        return;
    }
    int mid = (l + r) / 2;
    build(node * 2, l, mid);
    build(node * 2 + 1, mid + 1, r);
    st[node] = max(st[node * 2], st[node * 2 + 1]);
}

int query(int node, int l, int r, int ql, int qr)
{
    if (qr < l || r < ql)
        return -1;
    if (ql <= l && r <= qr)
        return st[node];
    int mid = (l + r) / 2;
    return max(query(node * 2, l, mid, ql, qr), query(node * 2 + 1, mid + 1, r, ql, qr));
}

int main()
{
    scanf("%d", &n);
    events.reserve(2 * n + 5);
    set_size.resize(2 * n + 5);
    ans.resize(n + 5);
    login_time.resize(n + 5);
    logout_time.resize(n + 5);
    player_monsters.resize(n + 5);

    int player_counter = 0;
    int event_counter = 0;

    for (int i = 0; i < 2 * n; ++i)
    {
        int k;
        scanf("%d", &k);
        if (k == 1)
        {
            Event e;
            e.type = 1;
            e.player_id = ++player_counter;
            int c;
            scanf("%d", &c);
            e.monsters.resize(c);
            for (int j = 0; j < c; ++j)
            {
                scanf("%d", &e.monsters[j]);
            }
            events.push_back(e);
        }
        else if (k == 2)
        {
            Event e;
            e.type = 2;
            e.player_id = -1; // To be assigned during processing
            events.push_back(e);
        }
    }

    for (size_t t = 0; t < events.size(); ++t)
    {
        Event &e = events[t];
        if (e.type == 1)
        {
            int pid = e.player_id;
            login_time[pid] = t;
            online_players.push(pid);
            player_monsters[pid] = e.monsters;

            for (int id : e.monsters)
            {
                if (!monster_present[id])
                {
                    monster_present[id] = true;
                    current_set_size++;
                }
            }
        }
        else if (e.type == 2)
        {
            if (online_players.empty())
            {
                // Ignore the command if no player is online
                set_size[t] = current_set_size;
                continue;
            }
            int pid = online_players.front();
            online_players.pop();
            logout_time[pid] = t;
            for (int id : player_monsters[pid])
            {
                if (monster_present[id])
                {
                    monster_present[id] = false;
                    current_set_size--;
                }
            }
        }
        set_size[t] = current_set_size;
    }

    int m = events.size();
    build(1, 0, m - 1);

    for (int pid = 1; pid <= player_counter; ++pid)
    {
        int l = login_time[pid];
        int r = logout_time[pid];
        ans[pid] = query(1, 0, m - 1, l, r);
    }

    for (int pid = 1; pid <= player_counter; ++pid)
    {
        cout << ans[pid] << '\n';
    }

    return 0;
}