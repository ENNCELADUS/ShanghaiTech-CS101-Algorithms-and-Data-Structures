#include <bits/stdc++.h>
using namespace std;

int main()
{
    int totalQuestions, consecutiveQuestions;
    scanf("%d %d", &totalQuestions, &consecutiveQuestions);

    vector<int> questionDifficulties(totalQuestions, 0);
    for (auto &difficulty : questionDifficulties)
    {
        scanf("%d", &difficulty);
    }

    vector<int> taSkillLevels(totalQuestions, 0);
    for (auto &skillLevel : taSkillLevels)
    {
        scanf("%d", &skillLevel);
    }

    vector<int> questionWeights(totalQuestions, 0);
    for (int j = 0; j < totalQuestions; ++j)
    {
        int s_min = max(0, j - consecutiveQuestions + 1);
        int s_max = min(totalQuestions - consecutiveQuestions, j);
        questionWeights[j] = max(0, s_max - s_min + 1);
    }

    vector<long long> weightedDifficulties(totalQuestions, 0);
    for (int i = 0; i < totalQuestions; i++)
    {
        weightedDifficulties[i] = (long long)questionDifficulties[i] * questionWeights[i];
    }

    // Sort Weighted Difficulties in Ascending Order
    sort(weightedDifficulties.begin(), weightedDifficulties.end());

    // Sort TA Skill Levels in Descending Order
    sort(taSkillLevels.begin(), taSkillLevels.end(), greater<int>());

    // Compute Total Difficulty
    long long totalDifficulty = 0;
    for (int i = 0; i < totalQuestions; i++)
    {
        totalDifficulty += weightedDifficulties[i] * (long long)taSkillLevels[i];
    }

    printf("%lld\n", totalDifficulty);
    return 0;
}
