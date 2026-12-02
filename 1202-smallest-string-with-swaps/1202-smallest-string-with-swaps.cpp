class Solution {
    vector<int> parent;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];   // path compression (halving)
            x = parent[x];
        }
        return x;
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);

        for (auto& p : pairs) {
            int a = find(p[0]), b = find(p[1]);
            if (a != b) parent[a] = b;
        }

        // Indices are visited in increasing order, so each group's index list is already sorted.
        unordered_map<int, vector<int>> groups;
        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(i);
        }

        for (auto& [root, idx] : groups) {
            string chars;
            for (int i : idx) chars += s[i];
            sort(chars.begin(), chars.end());
            for (int k = 0; k < idx.size(); k++) {
                s[idx[k]] = chars[k];
            }
        }
        return s;
    }
};