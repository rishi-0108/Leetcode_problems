
class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        sz.assign(n, 1);

        // Initialize DSU
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Build connected components
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        // Group indices and characters
        unordered_map<int, vector<int>> groups;

        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(i);
        }

        // Sort characters within each component
        for (auto &it : groups) {
            vector<int>& indices = it.second;

            string chars = "";

            for (int idx : indices) {
                chars += s[idx];
            }

            sort(chars.begin(), chars.end());

            // Put sorted characters back
            for (int j = 0; j < indices.size(); j++) {
                s[indices[j]] = chars[j];
            }
        }

        return s;
    }
};
