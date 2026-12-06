class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> degree;   // out - in

        for (auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            degree[p[0]]++;
            degree[p[1]]--;
        }

        int start = pairs[0][0];
        for (auto& [node, d] : degree) {
            if (d == 1) { start = node; break; }
        }

        vector<vector<int>> res;
        // stack holds (node, edge that led to it); the start node has no incoming edge
        vector<pair<int,int>> st;
        st.push_back({start, -1});

        while (!st.empty()) {
            int u = st.back().first;
            if (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();
                st.push_back({v, u});
            } else {
                int from = st.back().second;
                st.pop_back();
                if (from != -1) res.push_back({from, u});
            }
        }

        reverse(res.begin(), res.end());
        return res;
    }
};