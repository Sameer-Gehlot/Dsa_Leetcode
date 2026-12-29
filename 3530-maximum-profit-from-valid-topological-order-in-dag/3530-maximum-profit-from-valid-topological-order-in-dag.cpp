class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pred(n, 0);                      // pred[v]: bitmask of nodes that must precede v
        for (auto& e : edges) pred[e[1]] |= 1 << e[0];

        int full = 1 << n;
        vector<int> dp(full, -1);                    // -1 = unreachable
        dp[0] = 0;

        for (int mask = 0; mask < full; mask++) {
            if (dp[mask] < 0) continue;
            int pos = __builtin_popcount(mask) + 1;
            for (int v = 0; v < n; v++) {
                if (mask & (1 << v)) continue;             // already placed
                if ((pred[v] & mask) != pred[v]) continue; // a prerequisite is missing
                int nxt = mask | (1 << v);
                dp[nxt] = max(dp[nxt], dp[mask] + score[v] * pos);
            }
        }
        return dp[full - 1];
    }
};