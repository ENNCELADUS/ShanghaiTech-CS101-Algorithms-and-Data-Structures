#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Compare
{
    bool operator()(const pair<ll, ll> &a, const pair<ll, ll> &b) const
    {
        return a.first > b.first;
    }
};

int main()
{
    int m;
    scanf("%d", &m);

    priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, Compare> pq;

    for (int i = 0; i < m; i++)
    {
        ll fi, ci;
        scanf("%lld %lld", &fi, &ci);
        if (ci > 0)
        {
            pq.emplace(fi, ci);
        }
    }

    ll total = 0;

    while (pq.size() > 1)
    {
        pair<ll, ll> first = pq.top();
        pq.pop();
        ll f1 = first.first;
        ll c1 = first.second;

        if (c1 >= 2)
        {
            ll pairs = c1 / 2;
            total += pairs * (2 * f1);
            pq.emplace(2 * f1, pairs);
            if (c1 % 2 == 1)
            {
                pq.emplace(f1, 1);
            }
        }
        else
        {
            if (pq.empty())
            {
                break;
            }
            pair<ll, ll> second = pq.top();
            pq.pop();
            ll f2 = second.first;
            ll c2 = second.second;
            total += (f1 + f2);
            pq.emplace(f1 + f2, 1);
            if (c2 > 1)
            {
                pq.emplace(f2, c2 - 1);
            }
        }
    }

    cout << total << endl;
}
