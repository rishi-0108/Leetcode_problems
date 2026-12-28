class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        // Mark the coverage of existing bulbs
        for (int i = 0; i < n; i++) {
            int v = lights[i];

            if (v > 0) {
                int l = max(0, i - v);
                int r = min(n - 1, i + v);

                diff[l]++;
                diff[r + 1]--;
            }
        }

        int active = 0;
        int cnt = 0;
        int ans = 0;

        // Count consecutive unilluminated positions
        for (int i = 0; i < n; i++) {
            active += diff[i];

            if (active == 0) {
                cnt++;
            } else {
                ans += (cnt + 2) / 3;
                cnt = 0;
            }
        }

        // Handle an unilluminated segment at the end
        ans += (cnt + 2) / 3;

        return ans;
    }
};