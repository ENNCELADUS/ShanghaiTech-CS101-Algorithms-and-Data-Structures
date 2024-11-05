#include <iostream>
#include <cstdio>
#include <vector>
#include <queue>
#include <unordered_map>
#include <cmath>

const int MAXN = 200005; // Maximum number of operations (2 * n)

int n;
int unique_monster_counts[MAXN]; // Unique monster counts after each operation
int op_index = 0;                // Current operation index (1-based)

// Sparse Table for RMQ
int log_table[MAXN];
int st[MAXN][20]; // Sparse table

struct Player
{
    int login_index;
    int logout_index;
};

int main()
{
    scanf("%d", &n);
    int cnt_input = 2 * n;

    std::vector<Player> players(n + 1);
    std::vector<std::vector<int>> player_monsters(n + 1);
    std::unordered_map<int, int> monster_outside;
    std::queue<int> online_players;

    int current_monster_types = 0;
    int login_id = 1;
    int logout_id = 0;

    for (int i = 0; i < cnt_input; i++)
    {
        int k;
        scanf("%d", &k);
        op_index++; // Increment operation index

        if (k == 1)
        {
            // Player login
            int c;
            scanf("%d", &c);
            std::vector<int> monsters(c);
            for (int j = 0; j < c; ++j)
            {
                int monster;
                scanf("%d", &monster);
                monsters[j] = monster;
                if (++monster_outside[monster] == 1)
                {
                    current_monster_types++;
                }
            }
            player_monsters[login_id] = std::move(monsters);
            online_players.push(login_id);

            // Record player's login operation index
            players[login_id].login_index = op_index;

            // Record the unique monster count after this operation
            unique_monster_counts[op_index] = current_monster_types;

            login_id++;
        }
        else if (k == 2)
        {
            // Player logout
            if (!online_players.empty())
            {
                logout_id = online_players.front();
                online_players.pop();

                // Remove player's monsters
                for (const int &monster : player_monsters[logout_id])
                {
                    if (--monster_outside[monster] == 0)
                    {
                        current_monster_types--;
                    }
                }

                // Record player's logout operation index
                players[logout_id].logout_index = op_index;

                // Record the unique monster count after this operation
                unique_monster_counts[op_index] = current_monster_types;
            }
        }

        // If no login or logout occurred, still record the current unique monster count
        if (unique_monster_counts[op_index] == 0 && op_index > 1)
        {
            unique_monster_counts[op_index] = unique_monster_counts[op_index - 1];
        }
    }

    // Handle any remaining players (who didn't log out)
    while (!online_players.empty())
    {
        logout_id = online_players.front();
        online_players.pop();
        players[logout_id].logout_index = op_index; // Set logout index to the last operation
    }

    // Build log table for Sparse Table
    log_table[1] = 0;
    for (int i = 2; i <= op_index; i++)
    {
        log_table[i] = log_table[i / 2] + 1;
    }

    // Build the Sparse Table
    for (int i = 1; i <= op_index; i++)
    {
        st[i][0] = unique_monster_counts[i];
    }
    for (int j = 1; (1 << j) <= op_index; j++)
    {
        for (int i = 1; i + (1 << j) - 1 <= op_index; i++)
        {
            st[i][j] = std::max(st[i][j - 1], st[i + (1 << (j - 1))][j - 1]);
        }
    }

    // Answer queries for each player
    for (int i = 1; i <= n; ++i)
    {
        int l = players[i].login_index;
        int r = players[i].logout_index;
        int len = r - l + 1;
        int k = log_table[len];
        int max_unique = std::max(st[l][k], st[r - (1 << k) + 1][k]);
        printf("%d\n", max_unique);
    }

    return 0;
}