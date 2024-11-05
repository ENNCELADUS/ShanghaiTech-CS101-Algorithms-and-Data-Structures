#include <iostream>
#include <cstdio>
#include <vector>
#include <queue>
#include <unordered_map>
#include <algorithm>

void update_max_kinds(int player_id, std::vector<int> &ans, int current_types)
{
    ans[player_id] = std::max(ans[player_id], current_types);
}

int main()
{
    /**
     * @brief number of players
     */
    int n;
    scanf("%d", &n);
    int cnt_input = 2 * n;

    /**
     * @brief store the monsters for each player
     */
    std::vector<std::vector<int>> player_monsters(n + 1);

    /**
     * @brief store the players online
     */
    std::queue<int> online_players;

    /**
     * @brief store the monsters outside
     */
    std::unordered_map<int, int> monster_outside;

    /**
     * @brief store the max kinds of monsters outside for each player
     *
     */
    std::vector<int> ans(n + 1, 0);

    int current_monster_types = 0;
    int login_id = 1;

    for (int i = 0; i < cnt_input; i++)
    {
        int k;
        scanf("%d", &k);
        if (k == 1)
        {
            int c;
            scanf("%d", &c);
            std::vector<int> monsters;
            monsters.reserve(c);

            for (int i = 0; i < c; ++i)
            {
                int monster;
                scanf("%d", &monster);
                monsters.push_back(monster);
                monster_outside[monster]++;
                if (monster_outside[monster] == 1)
                {
                    current_monster_types++;
                }
            }

            player_monsters[login_id] = std::move(monsters); // Move instead of copy
            online_players.push(login_id);

            std::queue<int> temp = online_players;
            while (!temp.empty())
            {
                update_max_kinds(temp.front(), ans, current_monster_types);
                temp.pop();
            }

            login_id++;
        }
        else if (k == 2)
        {
            int logout_id = online_players.front();
            online_players.pop();

            for (const int &monster : player_monsters[logout_id])
            {
                if (--monster_outside[monster] == 0)
                {
                    current_monster_types--;
                }
            }

            std::queue<int> temp = online_players;
            while (!temp.empty())
            {
                update_max_kinds(temp.front(), ans, current_monster_types);
                temp.pop();
            }
        }
    }

    for (int i = 1; i <= n; ++i)
    {
        printf("%d\n", ans[i]);
    }

    return 0;
}