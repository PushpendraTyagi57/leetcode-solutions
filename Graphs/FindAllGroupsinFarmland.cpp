#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    vector<vector<int>> directions{{0, 1}, {1, 0}};
    pair<int, int> bfs(int row, int col, vector<vector<int>>& land) {
        int m = land.size();
        int n = land[0].size();

        int lastRow = row;
        int lastCol = col;

        queue<pair<int, int>> que;

        que.push({row, col});
        land[row][col] = 0;

        while (!que.empty()) {
            auto [currRow, currCol] = que.front();
            que.pop();

            for (auto& dir : directions) {
                int new_i = currRow + dir[0];
                int new_j = currCol + dir[1];

                if (new_i >= 0 && new_i < m && new_j >= 0 && new_j < n && land[new_i][new_j]) {
                    que.push({new_i, new_j});
                    land[new_i][new_j] = 0;
                    
                    lastRow = new_i;
                    lastCol = new_j;
                }
            }
        }

        return make_pair(lastRow, lastCol);
    }
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size();
        int n = land[0].size();

        vector<vector<int>> result;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (land[i][j] == 1) {
                    int startRow = i;
                    int startCol = j;
                    auto [endRow, endCol] = bfs(i, j, land);
                    result.push_back({startRow, startCol, endRow, endCol});
                }
            }
        }

        return result;
    }
};

int main()
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int m, n;
    cin >> m >> n;

    vector<vector<int>> land(m, vector<int>(n));

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> land[i][j];
        }
    }

    Solution *obj = new Solution();

    vector<vector<int>> ans = obj->findFarmland(land);

    cout << "[";
    for (int i = 0; i < ans.size(); i++)
    {
        cout << "[";
        for (int j = 0; j < ans[0].size(); j++) {
            cout << ans[i][j];
            if (j == ans[0].size() - 1) break;
            cout << ",";
        }
        cout << "]";
        if (i == ans.size() - 1) break;
        cout << ",";
    }
    cout << "]";
    return 0;
}