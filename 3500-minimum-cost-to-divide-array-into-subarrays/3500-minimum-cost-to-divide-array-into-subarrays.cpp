
class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<long long> prefNums(n + 1, 0);
        vector<long long> prefCost(n + 1, 0);

        for (int i = 0; i < n; i++) {
            prefNums[i + 1] = prefNums[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }

        const long long INF = LLONG_MAX / 2;
        vector<long long> dp(n + 1, INF);

        dp[0] = 0;

        for (int j = 1; j <= n; j++) {
            for (int i = 0; i < j; i++) {

                long long segmentCost =
                    prefNums[j] * (prefCost[j] - prefCost[i])
                    + 1LL * k * (prefCost[n] - prefCost[i]);

                dp[j] = min(dp[j], dp[i] + segmentCost);
            }
        }

        return dp[n];
    }
};
