#include <bits/stdc++.h>
using namespace std;

const int MAX_MONSTER_TYPE = 4e5 + 5;
const int MAX_LOGINS = 1e5 + 5;

/**
 * @brief Tracks number of monsters per login
 */
queue<int> monstersPerLoginQueue;

/**
 * @brief Stores monster IDs in order of appearance
 */
queue<int> monsterIdQueue;

/**
 * @brief Stores unique monster count at each login
 */
vector<int> uniqueMonstersAtLogin;

/**
 * @brief Frequency counter for each monster type
 */
vector<int> monsterFrequency;

/**
 * @brief Current count of unique monsters
 */
int uniqueMonsterCount = 0;

/**
 * @brief Monotonic queue for maximum values
 */
deque<int> maxValueQueue;

/**
 * @brief Index of oldest active login
 */
int loginWindowStart = 0;

/**
 * @brief Index of newest active login
 */
int loginWindowEnd = 0;

/**
 * @brief Stores maximum values for each logout
 */
vector<int> maxMonstersResults;

/**
 * @brief Number of login-logout pairs
 */
int numLoginPairs;

void login()
{
    int numMonstersInLogin, monsterId;
    scanf("%d", &numMonstersInLogin);
    monstersPerLoginQueue.push(numMonstersInLogin);

    for (int monsterIdx = 0; monsterIdx < numMonstersInLogin; monsterIdx++)
    {
        scanf("%d", &monsterId);
        monsterIdQueue.push(monsterId);
        if (monsterFrequency[monsterId] == 0)
        {
            uniqueMonsterCount++;
        }
        monsterFrequency[monsterId]++;
    }

    uniqueMonstersAtLogin.push_back(uniqueMonsterCount);
    int currentLoginIdx = uniqueMonstersAtLogin.size() - 1;

    while (!maxValueQueue.empty() &&
           uniqueMonstersAtLogin[maxValueQueue.back()] < uniqueMonstersAtLogin[currentLoginIdx])
    {
        maxValueQueue.pop_back();
    }
    maxValueQueue.push_back(currentLoginIdx);
    loginWindowEnd++;
}

void logout()
{
    int monstersToRemove = monstersPerLoginQueue.front();
    monstersPerLoginQueue.pop();

    for (int removeIdx = 0; removeIdx < monstersToRemove; removeIdx++)
    {
        int monsterId = monsterIdQueue.front();
        monsterIdQueue.pop();
        monsterFrequency[monsterId]--;
        if (monsterFrequency[monsterId] == 0)
        {
            uniqueMonsterCount--;
        }
    }

    maxMonstersResults.push_back(uniqueMonstersAtLogin[maxValueQueue.front()]);

    if (maxValueQueue.front() == loginWindowStart)
    {
        maxValueQueue.pop_front();
    }
    loginWindowStart++;
}

int main()
{
    scanf("%d", &numLoginPairs);
    monsterFrequency.resize(MAX_MONSTER_TYPE);

    for (int eventIdx = 0; eventIdx < 2 * numLoginPairs; eventIdx++)
    {
        int operationType;
        scanf("%d", &operationType);
        if (operationType == 1)
        {
            login();
        }
        else
        {
            logout();
        }
    }

    for (int maxMonsters : maxMonstersResults)
    {
        printf("%d\n", maxMonsters);
    }
    return 0;
}