#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main()
{
    int m;
    cin >> m;

    vector<pair<ll, ll>> freq_counts; // Pair of (frequency, count)

    for (int i = 0; i < m; ++i)
    {
        ll f_i, c_i;
        scanf("%lld %lld", &f_i, &c_i);
        if (c_i == 0)
            continue;
        ll power = 1;
        while (c_i > 0)
        {
            ll k = min(power, c_i);
            freq_counts.emplace_back(f_i, k);
            c_i -= k;
            power <<= 1;
        }
    }

    sort(freq_counts.begin(), freq_counts.end());

    queue<pair<ll, ll>> q1; // Original frequencies
    queue<pair<ll, ll>> q2; // Combined frequencies

    // Populate q1
    for (auto &[f, cnt] : freq_counts)
    {
        for (ll i = 0; i < cnt; ++i)
        {
            q1.emplace(f, 1);
        }
    }

    ll total_cost = 0;

    // Perform Huffman merging using two queues
    auto get_next = [&](queue<pair<ll, ll>> &a, queue<pair<ll, ll>> &b) -> pair<ll, ll>
    {
        if (a.empty())
        {
            auto val = b.front();
            b.pop();
            return val;
        }
        if (b.empty())
        {
            auto val = a.front();
            a.pop();
            return val;
        }
        if (a.front().first <= b.front().first)
        {
            auto val = a.front();
            a.pop();
            return val;
        }
        else
        {
            auto val = b.front();
            b.pop();
            return val;
        }
    };

    while (q1.size() + q2.size() > 1)
    {
        pair<ll, ll> first = get_next(q1, q2);
        pair<ll, ll> second = get_next(q1, q2);

        ll combined_freq = first.first + second.first;
        total_cost += combined_freq;

        q2.emplace(combined_freq, 1);
    }

    cout << total_cost << "\n";
    return 0;
}
