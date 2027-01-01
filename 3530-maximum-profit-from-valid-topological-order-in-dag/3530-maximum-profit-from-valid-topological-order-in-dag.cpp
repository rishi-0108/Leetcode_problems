
class Solution {
public:
    long long maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {

        vector<int> pre(n, 0);

        // Store prerequisites of every node
        for (auto &e : edges) {
            int u = e[0];
            int v = e[1];

            pre[v] |= (1 << u);
        }

        int total = 1 << n;

        vector<long long> dp(total, -1);

        dp[0] = 0;

        for (int mask = 0; mask < total; mask++) {

            if (dp[mask] == -1)
                continue;

            int position = __builtin_popcount(mask) + 1;

            for (int v = 0; v < n; v++) {

                // Skip already processed nodes
                if (mask & (1 << v))
                    continue;

                // Check whether all prerequisites are processed
                if ((mask & pre[v]) == pre[v]) {

                    int newMask = mask | (1 << v);

                    long long profit = dp[mask] +
                                       1LL * score[v] * position;

                    dp[newMask] = max(dp[newMask], profit);
                }
            }
        }

        return dp[total - 1];
    }
};
