#include <bits/stdc++.h>
using namespace std;

const long long INF = numeric_limits<long long>::max();

// Structure to represent each bus route
struct Route
{
    int num_stops;
    long long first_departure, interval;
    vector<int> stops;
    vector<long long> travel_times;
    vector<long long> cumulative_times;
};

int main()
{
    int num_stops, num_routes, start, end;
    long long initial_time;
    scanf("%d %d %lld %d %d", &num_stops, &num_routes, &initial_time, &start, &end);

    vector<Route> routes(num_routes);
    vector<vector<pair<int, int>>> stop_routes(num_stops + 1);

    for (int i = 0; i < num_routes; i++)
    {
        Route &route = routes[i];
        scanf("%d %lld %lld", &route.num_stops, &route.first_departure, &route.interval);

        route.stops.resize(route.num_stops);
        for (int j = 0; j < route.num_stops; j++)
        {
            scanf("%d", &route.stops[j]);
        }

        if (route.num_stops > 1)
        {
            route.travel_times.resize(route.num_stops - 1);
            for (int j = 0; j < route.num_stops - 1; j++)
            {
                scanf("%lld", &route.travel_times[j]);
            }
        }

        // Compute cumulative travel times
        route.cumulative_times.resize(route.num_stops, 0);
        for (int j = 1; j < route.num_stops; j++)
        {
            route.cumulative_times[j] = route.cumulative_times[j - 1] + route.travel_times[j - 1];
        }

        // Map each stop in the route to this route
        for (int j = 0; j < route.num_stops; j++)
        {
            stop_routes[route.stops[j]].emplace_back(i, j);
        }
    }

    // Initialize earliest arrival times
    vector<long long> earliest_arrivals(num_stops + 1, INF);
    earliest_arrivals[start] = initial_time;

    // Priority queue to process stops in order of earliest arrival time
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    pq.emplace(initial_time, start);

    while (!pq.empty())
    {
        auto [current_time, current_stop] = pq.top();
        pq.pop();

        if (current_stop == end)
        {
            printf("%lld", current_time);
            return 0;
        }

        if (current_time > earliest_arrivals[current_stop])
            continue;

        for (auto &[route_id, stop_index] : stop_routes[current_stop])
        {
            Route &route = routes[route_id];
            long long offset = route.cumulative_times[stop_index];

            // Calculate the earliest bus departure time
            long long time_diff = current_time - route.first_departure - offset;
            long long bus_count = (time_diff <= 0) ? 0 : (time_diff + route.interval - 1) / route.interval;
            long long bus_arrival_time = route.first_departure + bus_count * route.interval + offset;

            int next_stop_index = stop_index + 1;
            if (next_stop_index < route.num_stops)
            {
                int next_stop = route.stops[next_stop_index];
                long long arrival_time = bus_arrival_time + route.travel_times[stop_index];

                if (arrival_time < earliest_arrivals[next_stop])
                {
                    earliest_arrivals[next_stop] = arrival_time;
                    pq.emplace(arrival_time, next_stop);
                }
            }
        }
    }

    printf("%lld", (earliest_arrivals[end] == INF) ? -1 : earliest_arrivals[end]);
    return 0;
}