#include <cstdio>
#include <vector>
#include <queue>
using namespace std;

const int MAXN = 200003;
const int MAX_MONSTERS = 400003;

int n;
/**
 * @brief Store the monster type
 *
 */
vector<int> monster_set;

/**
 * @brief  Store the login time for each player
 *
 */
vector<int> login_time;
vector<int> logout_time;

/**
 * @brief Store the monsters for each player
 *
 */
vector<vector<int>> player_monsters;

/**
 * @brief ans[pid] shows the maximum number of monsters when player pid is online.
 *
 */
vector<int> ans;

/**
 * @brief Store the number of monsters for each type
 *
 */
int monster_count[MAX_MONSTERS];

/**
 * @brief Segment tree to store the maximum number of monsters in a range
 *
 */
int st[4 * MAXN];

struct Event
{
    int type; // 1 for login, 2 for logout
    int player_id;
    vector<int> monsters; // Only for login events
};

vector<Event> events;

queue<int> online_players;

int current_monster_set = 0;

void buildSegmentTree(int index, int left, int right)
{

    if (left == right)
    {
        st[index] = monster_set[left];
        return;
    }

    int mid = (left + right) / 2;
    buildSegmentTree(index * 2, left, mid);
    buildSegmentTree(index * 2 + 1, mid + 1, right);
    st[index] = max(st[index * 2], st[index * 2 + 1]);
}

int rangeQuery(int index, int left, int right, int queryLeft, int queryRight)
{
    if (queryRight < left || right < queryLeft)
        return -1;
    if (queryLeft <= left && right <= queryRight)
        return st[index];

    int mid = (left + right) / 2;

    return max(rangeQuery(index * 2, left, mid, queryLeft, queryRight),
               rangeQuery(index * 2 + 1, mid + 1, right, queryLeft, queryRight));
}

int main()
{
    scanf("%d", &n);
    events.reserve(2 * n + 5);
    monster_set.resize(2 * n + 5);
    ans.resize(n + 5);
    login_time.resize(n + 5);
    logout_time.resize(n + 5);
    player_monsters.resize(n + 5);

    int player_counter = 0;
    int event_counter = 0;

    int input_row = 2 * n;
    for (int i = 0; i < input_row; ++i)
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
            e.player_id = -1;
            events.push_back(e);
        }
    }

    size_t event_size = events.size();
    for (size_t t = 0; t < event_size; ++t)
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
                if (monster_count[id] == 0)
                {
                    current_monster_set++;
                }
                monster_count[id]++;
            }
        }
        else if (e.type == 2)
        {
            if (online_players.empty())
            {
                monster_set[t] = current_monster_set;
                continue;
            }
            int pid = online_players.front();
            online_players.pop();
            logout_time[pid] = t;
            for (int id : player_monsters[pid])
            {
                monster_count[id]--;
                if (monster_count[id] == 0)
                {
                    current_monster_set--;
                }
            }
        }
        monster_set[t] = current_monster_set;
    }

    int m = event_size;
    buildSegmentTree(1, 0, m - 1);

    for (int pid = 1; pid <= player_counter; ++pid)
    {
        int l = login_time[pid];
        int r = logout_time[pid];
        ans[pid] = rangeQuery(1, 0, m - 1, l, r);
    }

    for (int pid = 1; pid <= player_counter; ++pid)
    {
        printf("%d\n", ans[pid]);
    }

    return 0;
}