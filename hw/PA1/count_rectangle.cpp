#include <bits/stdc++.h>
using namespace std;

using LL = long long;

const int N = 2e5 + 7;

pair<int, int> points[N];

bool compare_by_y(const pair<int, int> p1, const pair<int, int> p2)
{
    return p1.second < p2.second;
}

int stack_left[N], stack_right[N];
int left_count, right_count;

int binary_search(int left, int right, int x)
{
    int original_right = right;
    while (left < right)
    {
        int mid = (left + right) >> 1;
        int current_x = points[stack_left[mid]].first;
        if (current_x < x)
        {
            left = mid + 1;
        }
        else
        {
            right = mid;
        }
    }
    return points[stack_left[original_right]].first > x ? original_right - left + 1 : 0;
}

LL divide_and_conquer(int left, int right)
{
    if (left >= right)
        return 0;
    int mid = (left + right) >> 1;
    LL result = 0;
    result += divide_and_conquer(left, mid);
    result += divide_and_conquer(mid + 1, right);
    sort(points + left, points + mid + 1);
    sort(points + mid + 1, points + right + 1);

    int index_left = left;
    left_count = right_count = 0;
    for (int i = mid + 1; i <= right; ++i)
    {
        int x = points[i].first, y = points[i].second;
        while (right_count != 0 && points[stack_right[right_count]].second > y)
        {
            right_count--;
        }
        while (index_left <= mid && points[index_left].first < x)
        {
            while (left_count != 0 && points[stack_left[left_count]].second < points[index_left].second)
            {
                left_count--;
            }
            stack_left[++left_count] = index_left;
            index_left++;
        }
        result += right_count == 0 ? left_count : binary_search(1, left_count, points[stack_right[right_count]].first);
        stack_right[++right_count] = i;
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