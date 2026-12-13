#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    string replaceDigits(string s) {
        int n = s.size();
        for (int i = 1; i < n; i += 2) {
            char c = s[i - 1];
            int x = s[i] - '0';
            c = char(c + x);
            s[i] = c;
        }
        return s;
    }
};

int main()
{
    string s;
    cin >> s;
    Solution *obj = new Solution();
    cout << obj->replaceDigits(s) << "\n";
    return 0;
}