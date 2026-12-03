
class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign a unique group to every ungrouped item
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Graphs and indegree arrays
        vector<vector<int>> itemGraph(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupGraph(m);
        vector<int> groupIndegree(m, 0);

        // Build both graphs
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                // Item-level dependency
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                // Group-level dependency
                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort using Kahn's algorithm
        auto topoSort = [](vector<vector<int>>& graph,
                           vector<int>& indegree,
                           int size) {

            queue<int> q;
            vector<int> order;

            for (int i = 0; i < size; i++) {
                if (indegree[i] == 0) {
                    q.push(i);
                }
            }

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                order.push_back(u);

                for (int v : graph[u]) {
                    indegree[v]--;

                    if (indegree[v] == 0) {
                        q.push(v);
                    }
                }
            }

            if (order.size() != size) {
                return vector<int>();
            }

            return order;
        };

        // Sort groups
        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree, m);

        if (groupOrder.empty()) {
            return {};
        }

        // Sort all items
        vector<int> itemOrder =
            topoSort(itemGraph, itemIndegree, n);

        if (itemOrder.empty()) {
            return {};
        }

        // Collect items belonging to each group
        vector<vector<int>> groupedItems(m);

        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        // Construct final answer according to group order
        vector<int> ans;

        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
