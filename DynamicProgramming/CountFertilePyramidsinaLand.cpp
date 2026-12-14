#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    int countInvPyramid(vector<vector<int>> grid) {
        int m = grid.size();
        int n = grid[0].size();

        int count = 0;
        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n - 1; j++) {
                if (grid[i][j] && grid[i - 1][j]) {
                    grid[i][j] = min(grid[i - 1][j - 1], grid[i - 1][j + 1]) + 1;
                    count += grid[i][j] - 1;
                }
            }
        }

        return count;
    }
    int countPyramids(vector<vector<int>>& grid) {
        int result = countInvPyramid(grid);
        reverse(grid.begin(), grid.end());
        result += countInvPyramid(grid);
        return result;
    }
};

int main()
{
    int m, n;
    cin >> m >> n;
    
    vector<vector<int>> grid(m, vector<int>(n));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];
        }
    }

    Solution *obj = new Solution();

    cout << obj->countPyramids(grid) << "\n";
    return 0;
}