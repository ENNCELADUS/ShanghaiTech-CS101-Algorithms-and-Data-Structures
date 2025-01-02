#include <bits/stdc++.h>
using namespace std;

const int MAX_SEQUENCES = 1e6;
const int MOD = 1e9 + 7;

struct DPState
{
    long long count_mod;
    long long count_seq;
};

vector<vector<DPState>> computeDP(int sequence_length, int target_digit)
{
    vector<vector<DPState>> dp(sequence_length + 2, vector<DPState>(10, {0, 0}));

    // Base case: At the last position, only the target digit is valid
    dp[sequence_length][target_digit] = {1, 1};

    // Fill DP table from position sequence_length-1 down to 1
    for (int position = sequence_length - 1; position >= 1; position--)
    {
        for (int digit = 0; digit <= 9; digit++)
        {
            if (digit > 0)
            {
                dp[position][digit].count_mod = (dp[position][digit].count_mod + dp[position + 1][digit - 1].count_mod) % MOD;
                dp[position][digit].count_seq += dp[position + 1][digit - 1].count_seq;
                if (dp[position][digit].count_seq > MAX_SEQUENCES)
                    dp[position][digit].count_seq = MAX_SEQUENCES;
            }
            if (digit < 9)
            {
                dp[position][digit].count_mod = (dp[position][digit].count_mod + dp[position + 1][digit + 1].count_mod) % MOD;
                dp[position][digit].count_seq += dp[position + 1][digit + 1].count_seq;
                if (dp[position][digit].count_seq > MAX_SEQUENCES)
                    dp[position][digit].count_seq = MAX_SEQUENCES;
            }
        }
    }
    return dp;
}

// Function to construct the nth smallest number
string constructNumber(int nth_sequence, int start_digit, int target_digit, int sequence_length, const vector<vector<DPState>> &dp)
{
    string number = to_string(start_digit);
    int current_digit = start_digit;

    for (int position = 1; position < sequence_length; position++)
    {
        vector<int> next_digits;
        if (current_digit > 0)
            next_digits.push_back(current_digit - 1);
        if (current_digit < 9)
            next_digits.push_back(current_digit + 1);
        sort(next_digits.begin(), next_digits.end());

        bool found = false;
        for (int next_digit : next_digits)
        {
            long long count = dp[position + 1][next_digit].count_seq;
            if (nth_sequence <= count)
            {
                number += to_string(next_digit);
                current_digit = next_digit;
                found = true;
                break;
            }
            else
            {
                nth_sequence -= count;
            }
        }
        if (!found)
            return "-1";
    }

    return (current_digit == target_digit) ? number : "-1";
}

int main()
{
    int start_digit, target_digit, sequence_length, num_queries;
    scanf("%d %d %d %d", &start_digit, &target_digit, &sequence_length, &num_queries);

    vector<int> queries(num_queries);
    for (int &query : queries)
    {
        scanf("%d", &query);
    }

    // Precompute DP
    vector<vector<DPState>> dp = computeDP(sequence_length, target_digit);

    long long total_mod = dp[1][start_digit].count_mod;
    printf("%lld\n", total_mod % MOD);

    if (num_queries == 0)
    {
        return 0;
    }

    // Total sequences for query handling
    long long total_seq = dp[1][start_digit].count_seq;

    // Process each query
    for (int nth_sequence : queries)
    {
        if (nth_sequence > total_seq)
        {
            printf("-1\n");
        }
        else
        {
            string result = constructNumber(nth_sequence, start_digit, target_digit, sequence_length, dp);
            printf("%s\n", result.c_str());
        }
    }

    return 0;
}