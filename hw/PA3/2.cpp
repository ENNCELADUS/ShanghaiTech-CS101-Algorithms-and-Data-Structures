#include <bits/stdc++.h>
using namespace std;

int main()
{
    int totalQuestions, consecutiveQuestions;
    scanf("%d %d", &totalQuestions, &consecutiveQuestions);

    vector<int> questionDifficulties(totalQuestions);
    for (auto &difficulty : questionDifficulties)
    {
        scanf("%d", &difficulty);
    }

    vector<int> taSkillLevels(totalQuestions);
    for (auto &skillLevel : taSkillLevels)
    {
        scanf("%d", &skillLevel);
    }

    vector<int> questionWeights(totalQuestions);
    for (int i = 0; i < totalQuestions; i++)
    {
        if (i < consecutiveQuestions - 1)
        {
            questionWeights[i] = i + 1;
        }
        else if (i > totalQuestions - consecutiveQuestions)
        {
            questionWeights[i] = totalQuestions - i;
        }
        else
        {
            questionWeights[i] = consecutiveQuestions;
        }
    }

    vector<long long> weightedDifficulties(totalQuestions);
    for (int i = 0; i < totalQuestions; i++)
    {
        weightedDifficulties[i] = (long long)questionDifficulties[i] * questionWeights[i];
    }

    sort(weightedDifficulties.begin(), weightedDifficulties.end());
    sort(taSkillLevels.begin(), taSkillLevels.end(), greater<int>());

    long long totalDifficulty = 0;
    for (int i = 0; i < totalQuestions; i++)
    {
        totalDifficulty += weightedDifficulties[i] * (long long)taSkillLevels[i];
    }

    printf("%lld\n", totalDifficulty);
    return 0;
}