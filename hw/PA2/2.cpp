#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main()
{
    int m;
    cin >> m;

    /**
     * @brief Priority queue to store the pairs of frequency and count.
     *
     * min-heap on frequency
     */
    priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, greater<pair<ll, ll>>> frequency_queue;

    for (int i = 0; i < m; ++i)
    {
        ll f_i, c_i;
        scanf("%lld %lld", &f_i, &c_i);
        for (int j = 0; j < c_i; ++j)
        {
            frequency_queue.push({f_i, 1});
        }
    }

    ll total_cost = 0;
    while (frequency_queue.size() > 1)
    {
        auto [f1, c1] = frequency_queue.top();
        frequency_queue.pop();
        auto [f2, c2] = frequency_queue.top();
        frequency_queue.pop();

        ll combined_freq = f1 + f2;
        ll combined_count = c1 + c2;

        total_cost += combined_freq;

        frequency_queue.push({combined_freq, combined_count});
    }

    cout << total_cost << endl;
    return 0;
}