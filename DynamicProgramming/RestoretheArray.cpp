#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    const int MOD = 1e9 + 7;
    int n;
    vector<int> dp;
    int solve(int idx, string& s, int& k) {
        if (idx >= n)
            return 1;

        if (s[idx] == '0')
            return 0;

        if (dp[idx] != -1)
            return dp[idx];
        
        long long num = 0;
        long long ans = 0;
        for (int i = idx; i < n; i++) {
            num = num * 10 + (s[i] - '0');
            if (num > k) break;
            ans = (ans + solve(i + 1, s, k)) % MOD;
        }
        return dp[idx] = ans;
    }
    int numberOfArrays(string s, int k) {
        n = s.size();
        dp.assign(n + 1, -1);
        return solve(0, s, k);
    }
};

int main()
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    string s;
    cin >> s;
    int k;
    cin >> k;
    Solution *obj = new Solution();
    cout << obj->numberOfArrays(s, k) << "\n";
    return 0;
}