class Solution {
    long long count(vector<vector<int>>& g) {
        int m = g.size(), n = g[0].size();
        vector<int> prev(n, 0), cur(n, 0);
        long long total = 0;

        for (int i = m - 1; i >= 0; i--) {
            for (int j = 0; j < n; j++) {
                if (g[i][j] == 0) cur[j] = 0;
                else if (i == m - 1 || j == 0 || j == n - 1) cur[j] = 1;
                else cur[j] = 1 + min({prev[j - 1], prev[j], prev[j + 1]});

                if (cur[j] > 1) total += cur[j] - 1;
            }
            swap(prev, cur);
        }
        return total;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        long long ans = count(grid);
        reverse(grid.begin(), grid.end());   // inverse pyramids = pyramids of the flipped grid
        ans += count(grid);
        return ans;
    }
};