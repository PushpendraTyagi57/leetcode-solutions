#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n = nums.size();
        unordered_map<int, int> mp;
        for (int i = 0; i < n; i++) {
            mp[nums[i]] = i;
        }

        for (auto& operation : operations) {
            int firstNum = operation[0];
            int secondNum = operation[1];
            int index = mp[firstNum];
            mp.erase(firstNum);
            mp[secondNum] = index;
        }

        for (auto& it : mp) {
            nums[it.second] = it.first;
        }

        return nums;
    }
};

int main()
{
    int n;
    cin >> n;

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    int m;
    cin >> m;

    vector<vector<int>> operations(m, vector<int>(2));
    for (int i = 0; i < m; i++) {
        cin >> operations[i][0] >> operations[i][1];
    }

    Solution* obj = new Solution();
    vector<int> ans = obj->arrayChange(nums, operations);
    cout << "[";
    for (int i = 0; i < n; i++) {
        cout << ans[i];
        if (i == n - 1) break;
        cout << ",";
    }
    cout << "]";
    return 0;
}