#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int n = nums.size();
        long long highest = -1e9;
        long long secondHighest = -1e9;
        
        for (int i = 0; i < n; i++) {
            int num = abs(nums[i]);
            if (num > highest) {
                secondHighest = highest;
                highest = num;
            }
            else if (num > secondHighest) {
                secondHighest = num;
            }
        }

        return abs(1e5 * highest * secondHighest);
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

    Solution *obj = new Solution();
    cout << obj->maxProduct(nums) << "\n";
    return 0;
}