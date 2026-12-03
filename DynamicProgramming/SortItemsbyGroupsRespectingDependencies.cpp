#include <bits/stdc++.h>

using namespace std;

class Solution
{
public:
    vector<int> topologicalSort(unordered_map<int, vector<int>> &adj, vector<int> &inDegree)
    {
        queue<int> que;
        for (int i = 0; i < inDegree.size(); i++)
        {
            if (inDegree[i] == 0)
                que.push(i);
        }

        vector<int> result;
        while (!que.empty())
        {
            int u = que.front();
            que.pop();
            result.push_back(u);
            for (int &v : adj[u])
            {
                inDegree[v]--;
                if (inDegree[v] == 0)
                    que.push(v);
            }
        }

        return result.size() == inDegree.size() ? result : vector<int>();
    }

    vector<int> sortItems(int n, int m, vector<int> &group, vector<vector<int>> &beforeItems)
    {
        for (int i = 0; i < n; i++)
        {
            if (group[i] == -1)
                group[i] = m++;
        }

        unordered_map<int, vector<int>> itemGraph;
        vector<int> itemIndegree(n, 0);

        unordered_map<int, vector<int>> groupGraph;
        vector<int> groupIndegree(m, 0);

        for (int i = 0; i < n; i++)
        {
            for (int prev : beforeItems[i])
            {
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                if (group[i] != group[prev])
                {
                    int prevItemGroup = group[prev];
                    int currItemGroup = group[i];

                    groupGraph[prevItemGroup].push_back(currItemGroup);
                    groupIndegree[currItemGroup]++;
                }
            }
        }

        vector<int> itemOrder = topologicalSort(itemGraph, itemIndegree);
        vector<int> groupOrder = topologicalSort(groupGraph, groupIndegree);

        if (itemOrder.size() != n || groupOrder.size() != m)
            return {};

        unordered_map<int, vector<int>> groupToItemsInOrder;
        for (int &item : itemOrder)
        {
            int itemGroup = group[item];
            groupToItemsInOrder[itemGroup].push_back(item);
        }

        vector<int> result;
        for (int &g : groupOrder)
        {
            vector<int> &temp = groupToItemsInOrder[g];
            for (int num : temp)
                result.push_back(num);
        }

        return result;
    }
};

int main()
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<int> group(n);
    for (int i = 0; i < n; i++)
    {
        cin >> group[i];
    }

    vector<vector<int>> beforeItems(n);
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        beforeItems[i].resize(x);
        for (int j = 0; j < x; j++)
        {
            cin >> beforeItems[i][j];
        }
    }

    Solution *obj = new Solution();
    vector<int> ans = obj->sortItems(n, m, group, beforeItems);
    cout << "[";
    for (int i = 0; i < ans.size(); i++)
    {
        cout << ans[i];
        if (i == ans.size() - 1)
            break;
        cout << ", ";
    }
    cout << "]";
    return 0;
}