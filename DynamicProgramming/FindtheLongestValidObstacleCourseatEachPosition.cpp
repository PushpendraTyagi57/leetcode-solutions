#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    vector<int> longestObstacleCourseAtEachPosition(vector<int>& obstacles) {
        int n = obstacles.size();
        vector<int> LIS;
        vector<int> result(n);
        for (int i = 0; i < n; i++) {
            int idx = upper_bound(LIS.begin(), LIS.end(), obstacles[i]) - LIS.begin();
            if (idx == LIS.size())
                LIS.push_back(obstacles[i]);
            else
                LIS[idx] = obstacles[i];
            
            result[i] = idx + 1;
        }

        return result;
    }
};

int main()
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> obstacles(n);
    for (int i = 0; i < n; i++)
    {
        cin >> obstacles[i];
    }

    Solution* obj = new Solution();
    vector<int> ans = obj->longestObstacleCourseAtEachPosition(obstacles);
    cout << "[";
    for (int i = 0; i < n; i++) {
        cout << ans[i];
        if (i == n - 1) break;
        cout << ", ";
    }
    cout << "]";
    return 0;
}