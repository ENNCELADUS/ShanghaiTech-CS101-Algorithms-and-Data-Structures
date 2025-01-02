#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;

struct Route
{
    int stops;
    long long first, interval;
    vector<int> seq;
    vector<long long> times, cumTimes;
};

int main()
{
    int n, m, s, e;
    long long t0;
    scanf("%d %d %lld %d %d", &n, &m, &t0, &s, &e);

    vector<Route> routes(m);
    vector<vector<pair<int, int>>> stopMap(n + 1);

    for (int i = 0; i < m; i++)
    {
        Route &r = routes[i];
        scanf("%d %lld %lld", &r.stops, &r.first, &r.interval);

        r.seq.resize(r.stops);
        for (int &stop : r.seq)
            scanf("%d", &stop);

        if (r.stops > 1)
        {
            r.times.resize(r.stops - 1);
            for (long long &t : r.times)
                scanf("%lld", &t);
        }

        r.cumTimes.resize(r.stops, 0);
        for (int j = 1; j < r.stops; j++)
            r.cumTimes[j] = r.cumTimes[j - 1] + r.times[j - 1];

        for (int j = 0; j < r.stops; j++)
            stopMap[r.seq[j]].emplace_back(i, j);
    }

    vector<long long> dist(n + 1, INF);
    dist[s] = t0;

    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    pq.emplace(t0, s);

    while (!pq.empty())
    {
        auto [time, stop] = pq.top();
        pq.pop();

        if (stop == e)
        {
            printf("%lld", time);
            return 0;
        }

        if (time > dist[stop])
            continue;

        for (auto &[rId, idx] : stopMap[stop])
        {
            Route &r = routes[rId];
            long long tTravel = r.cumTimes[idx];
            long long tSince = time - r.first - tTravel;
            long long wait = max(0LL, (tSince + r.interval - 1) / r.interval);
            long long tDep = r.first + wait * r.interval;
            long long tArr = tDep + tTravel;

            for (int j = idx + 1; j < r.stops; j++)
            {
                int nextStop = r.seq[j];
                long long nextArr = tArr + (r.cumTimes[j] - r.cumTimes[idx]);

                if (nextArr < dist[nextStop])
                {
                    dist[nextStop] = nextArr;
                    pq.emplace(nextArr, nextStop);
                }
            }
        }
    }

    printf("%lld", dist[e] == INF ? -1 : dist[e]);
    return 0;
}