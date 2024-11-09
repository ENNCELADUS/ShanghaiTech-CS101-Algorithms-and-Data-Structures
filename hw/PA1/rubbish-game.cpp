#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200003;
const int MAX_MONSTERS = 400003;

int n;

/**
 * @brief Store the monster count after each event
 *
 */
vector<int> monster_set;

/**
 * @brief Store the login time for each player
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
int monster_count[MAX_MONSTERS] = {0};

/**
 * @brief Segment tree to store the maximum number of monsters in a range
 *
 */
int st[4 * MAXN];

/**
 * @brief Queue to manage online players
 *
 */
queue<int> online_players;

/**
 * @brief Current number of distinct monsters active in the game
 *
 */
int current_monster_set = 0;

/**
 * @brief Builds the segment tree for range maximum queries
 *
 * @param index Current index in the segment tree
 */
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

/**
 * @brief Performs a range maximum query on the segment tree
 * @return int maximum number of monsters in the query range
 */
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
    monster_set.reserve(2 * n + 5);
    ans.resize(n + 5);
    login_time.resize(n + 5);
    logout_time.resize(n + 5);
    player_monsters.resize(n + 5);

    int player_counter = 0;
    int current_time = 0;

    int input_row = 2 * n;
    for (int i = 0; i < input_row; ++i)
    {
        int k;
        scanf("%d", &k);
        if (k == 1)
        {
            int pid = ++player_counter;
            int c;
            scanf("%d", &c);
            vector<int> monsters(c);
            for (int j = 0; j < c; ++j)
            {
                scanf("%d", &monsters[j]);
            }
            login_time[pid] = current_time;
            online_players.push(pid);
            player_monsters[pid] = monsters;

            for (int id : monsters)
            {
                if (monster_count[id] == 0)
                {
                    current_monster_set++;
                }
                monster_count[id]++;
            }
            monster_set.push_back(current_monster_set);
            current_time++;
        }
        else if (k == 2)
        {
            if (online_players.empty())
            {
                monster_set.push_back(current_monster_set);
                current_time++;
                continue;
            }
            int pid = online_players.front();
            online_players.pop();
            logout_time[pid] = current_time;
            for (int id : player_monsters[pid])
            {
                monster_count[id]--;
                if (monster_count[id] == 0)
                {
                    current_monster_set--;
                }
            }
            monster_set.push_back(current_monster_set);
            current_time++;
        }
    }

    int m = monster_set.size();
    buildSegmentTree(1, 0, m - 1);

    for (int pid = 1; pid <= player_counter; ++pid)
    {
        int l = login_time[pid];
        int r = logout_time[pid];
        ans[pid] = rangeQuery(1, 0, m - 1, l, r);
        printf("%d\n", ans[pid]);
    }

    return 0;
}
