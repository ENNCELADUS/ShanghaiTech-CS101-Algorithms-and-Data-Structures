#include <bits/stdc++.h>
using namespace std;

using LL = long long;

const int N = 2e5 + 7;

pair<int, int> points[N];

bool compare_by_y(const pair<int, int> &p1, const pair<int, int> &p2)
{
    return p1.second < p2.second;
}

int stack_lower[N], stack_upper[N];
int lower_count, upper_count;

int binary_search(int left, int right, int x)
{
    int original_right = right;
    while (left < right)
    {
        int mid = (left + right) >> 1;
        int current_x = points[stack_lower[mid]].first;
        if (current_x < x)
        {
            left = mid + 1;
        }
        else
        {
            right = mid;
        }
    }
    return points[stack_lower[original_right]].first > x ? original_right - left + 1 : 0;
}

LL divide_and_conquer(int lower, int upper)
{
    if (lower >= upper)
        return 0;
    int mid = (lower + upper) >> 1;
    LL result = 0;
    result += divide_and_conquer(lower, mid);     // Solve for lower half
    result += divide_and_conquer(mid + 1, upper); // Solve for upper half

    // Sort both halves by x-coordinate
    sort(points + lower, points + mid + 1);
    sort(points + mid + 1, points + upper + 1);

    int index_lower = lower;
    lower_count = upper_count = 0;

    // Merge step: count rectangles across halves
    for (int i = mid + 1; i <= upper; ++i)
    {
        int x = points[i].first, y = points[i].second;

        // Update stack_upper to maintain points with increasing y-coordinate
        while (upper_count != 0 && points[stack_upper[upper_count]].second > y)
        {
            upper_count--;
        }

        // Process lower half points with x-coordinate less than current upper point
        while (index_lower <= mid && points[index_lower].first < x)
        {
            // Update stack_lower to maintain points with non-increasing y-coordinate
            while (lower_count != 0 && points[stack_lower[lower_count]].second < points[index_lower].second)
            {
                lower_count--;
            }
            stack_lower[++lower_count] = index_lower;
            index_lower++;
        }

        // Count valid rectangles
        if (upper_count == 0)
        {
            result += lower_count;
        }
        else
        {
            result += binary_search(1, lower_count, points[stack_upper[upper_count]].first);
        }

        stack_upper[++upper_count] = i;
    }
    return result;
}

int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
    {
        cin >> points[i].first >> points[i].second;
    }
    sort(points, points + n, compare_by_y);
    cout << divide_and_conquer(0, n - 1) << '\n';
    return 0;
}