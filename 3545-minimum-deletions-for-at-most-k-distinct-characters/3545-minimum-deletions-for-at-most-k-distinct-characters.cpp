class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> freq(26, 0);

        // Count frequency of each character
        for (char c : s) {
            freq[c - 'a']++;
        }

        // Sort frequencies in descending order
        sort(freq.rbegin(), freq.rend());

        int ans = 0;

        // Delete all occurrences beyond the first k characters
        for (int i = k; i < 26; i++) {
            ans += freq[i];
        }

        return ans;
    }
};