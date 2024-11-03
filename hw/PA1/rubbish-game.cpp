#include <iostream>
#include <vector>
#include <queue>
#include <set>
#include <algorithm>

int main()
{
    /**
     * @brief number of players
     */
    int n;
    std::cin >> n;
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
    std::set<int> outside_monsters;

    /**
     * @brief store the max kinds of monsters outside for each player
     *
     */
    std::vector<int> ans;

    int login_id = 1;

    while (cnt_input--)
    {
        int k;
        std::cin >> k;
        if (k == 1)
        {
            int c;
            std::cin >> c;
            std::vector<int> monsters;
            for (int i = 0; i < c; ++i)
            {
                int monster;
                std::cin >> monster;
                monsters.push_back(monster);
                outside_monsters.insert(monster);
            }

            // Update the max kinds
            std::queue<int> temp = online_players;
            while (!temp.empty())
            {
                int pid = temp.front();
                temp.pop();
                ans[pid] = std::max(ans[pid], (int)outside_monsters.size());
            }

            login_id++;
        }
        else if (k == 2)
        {
            if (!online_players.empty())
            {
                int logout_id = online_players.front();
                online_players.pop();

                for (int monster : player_monsters[logout_id])
                {
                    bool should_erase = true;
                    std::queue<int> temp = online_players;
                    while (!temp.empty())
                    {
                        int pid = temp.front();
                        temp.pop();
                        if (std::find(player_monsters[pid].begin(),
                                      player_monsters[pid].end(),
                                      monster) != player_monsters[pid].end())
                        {
                            should_erase = false;
                            break;
                        }
                    }
                    if (should_erase)
                    {
                        outside_monsters.erase(monster);
                    }
                }

                std::queue<int> temp = online_players;
                while (!temp.empty())
                {
                    int pid = temp.front();
                    temp.pop();
                    ans[pid] = std::max(ans[pid], (int)outside_monsters.size());
                }
            }
        }
    }

    // Output the answers
    for (int i = 1; i <= n; ++i)
    {
        std::cout << ans[i] << "\n";
    }

    return 0;
}