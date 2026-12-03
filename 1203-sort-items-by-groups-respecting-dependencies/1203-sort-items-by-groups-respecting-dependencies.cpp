class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {
        int groups = m;

        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = groups++;
        }

        vector<vector<int>> itemGraph(n), groupGraph(groups);
        vector<int> itemIndegree(n, 0), groupIndegree(groups, 0);

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                if (group[i] != group[prev]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        auto topoSort = [](vector<vector<int>>& graph,
                           vector<int>& indegree) {
            queue<int> q;
            vector<int> order;

            for (int i = 0; i < indegree.size(); i++) {
                if (indegree[i] == 0)
                    q.push(i);
            }

            while (!q.empty()) {
                int u = q.front();
                q.pop();
                order.push_back(u);

                for (int v : graph[u]) {
                    if (--indegree[v] == 0)
                        q.push(v);
                }
            }

            return order;
        };

        vector<int> groupOrder = topoSort(groupGraph, groupIndegree);
        vector<int> itemOrder = topoSort(itemGraph, itemIndegree);

        if (groupOrder.size() != groups || itemOrder.size() != n)
            return {};

        vector<vector<int>> orderedItems(groups);

        for (int item : itemOrder) {
            orderedItems[group[item]].push_back(item);
        }

        vector<int> ans;

        for (int g : groupOrder) {
            for (int item : orderedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};