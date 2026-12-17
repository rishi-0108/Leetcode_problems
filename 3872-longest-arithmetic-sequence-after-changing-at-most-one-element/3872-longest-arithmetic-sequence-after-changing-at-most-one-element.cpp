
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 2), right(n, 2);

        // Longest arithmetic subarray ending at i
        for (int i = 2; i < n; i++) {
            if ((long long)nums[i] - nums[i - 1] ==
                (long long)nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Longest arithmetic subarray starting at i
        for (int i = n - 3; i >= 0; i--) {
            if ((long long)nums[i + 1] - nums[i] ==
                (long long)nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 2;

        for (int i = 0; i < n; i++) {

            // Without changing any element
            ans = max(ans, left[i]);
            ans = max(ans, right[i]);

            // Change nums[i] and extend from the left
            if (i > 0) {
                ans = max(ans, left[i - 1] + 1);
            }

            // Change nums[i] and extend from the right
            if (i < n - 1) {
                ans = max(ans, right[i + 1] + 1);
            }

            // Change nums[i] and join both sides
            if (i > 0 && i < n - 1) {

                long long diff =
                    (long long)nums[i + 1] - nums[i - 1];

                if (diff % 2 == 0) {
                    long long d = diff / 2;

                    int l = 1, r = 1;

                    if (i >= 2 &&
                        (long long)nums[i - 1] - nums[i - 2] == d) {
                        l = left[i - 1];
                    }

                    if (i + 2 < n &&
                        (long long)nums[i + 2] - nums[i + 1] == d) {
                        r = right[i + 1];
                    }

                    ans = max(ans, l + 1 + r);
                }
            }
        }

        return ans;
    }
};
