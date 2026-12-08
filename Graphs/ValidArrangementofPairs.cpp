#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> inDegree;
        unordered_map<int, int> outDegree;
        for (auto& pair : pairs) {
            int u = pair[0];
            int v = pair[1];

            adj[u].push_back(v);

            inDegree[v]++;
            outDegree[u]++;
        }

        int startNode = -1;

        for (auto& it : outDegree) {
            int node = it.first;

            int outDegreeOfCurrNode = outDegree[node];
            int inDegreeOfCurrNode = (inDegree.count(node) ? inDegree[node] : 0);

            if (outDegreeOfCurrNode - inDegreeOfCurrNode == 1) {
                startNode = node;
                break;
            }
        }

        vector<int> eulerPath;
        stack<int> st;
        st.push(startNode);
        while (!st.empty()) {
            int curr = st.top();
            if (!adj[curr].empty()) {
                st.push(adj[curr].back());
                adj[curr].pop_back();
            }
            else {
                eulerPath.push_back(curr);
                st.pop();
            }
        }

        reverse(eulerPath.begin(), eulerPath.end());
        vector<vector<int>> result;
        
        for (int i = 0; i < eulerPath.size() - 1; i++) {
            result.push_back({eulerPath[i], eulerPath[i + 1]});
        }

        return result;
    }
};

int main()
{
    int n;
    cin >> n;
    
    vector<vector<int>> pairs(n, vector<int>(2));

    for (int i = 0; i < n; i++) {
        cin >> pairs[i][0] >> pairs[i][1];
    }

    Solution* obj = new Solution();

    vector<vector<int>> ans = obj->validArrangement(pairs);
    cout << "[";
    for (int i = 0; i < n; i++) {
        cout << "[";
        for (int j = 0; j < 2; j++) {
            cout << ans[i][j];
            if (j == 1) break;
            cout << ",";
        }
        cout << "]";
        if (i == n - 1) break;
        cout << ",";
    }
    cout << "]";
    return 0;
}