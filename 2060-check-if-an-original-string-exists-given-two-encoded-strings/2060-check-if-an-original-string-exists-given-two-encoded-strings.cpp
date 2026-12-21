class Solution {
    string a, b;
    int n, m;
    vector<char> seen;

    bool dfs(int i, int j, int diff) {
        if (i == n && j == m) return diff == 0;

        int key = (i * (m + 1) + j) * 2000 + diff + 1000;
        if (seen[key]) return false;      // already explored and failed
        seen[key] = 1;

        if (diff == 0) {
            if (i < n && isdigit(a[i])) {
                int num = 0;
                for (int k = i; k < n && isdigit(a[k]) && k - i < 3; k++) {
                    num = num * 10 + (a[k] - '0');
                    if (dfs(k + 1, j, num)) return true;
                }
                return false;
            }
            if (j < m && isdigit(b[j])) {
                int num = 0;
                for (int k = j; k < m && isdigit(b[k]) && k - j < 3; k++) {
                    num = num * 10 + (b[k] - '0');
                    if (dfs(i, k + 1, -num)) return true;
                }
                return false;
            }
            if (i < n && j < m && a[i] == b[j]) return dfs(i + 1, j + 1, 0);
            return false;
        }

        if (diff > 0) {                   // s1 is ahead, s2 must catch up
            if (j == m) return false;
            if (isdigit(b[j])) {
                int num = 0;
                for (int k = j; k < m && isdigit(b[k]) && k - j < 3; k++) {
                    num = num * 10 + (b[k] - '0');
                    if (dfs(i, k + 1, diff - num)) return true;
                }
                return false;
            }
            return dfs(i, j + 1, diff - 1);
        }

        // diff < 0: s2 is ahead, s1 must catch up
        if (i == n) return false;
        if (isdigit(a[i])) {
            int num = 0;
            for (int k = i; k < n && isdigit(a[k]) && k - i < 3; k++) {
                num = num * 10 + (a[k] - '0');
                if (dfs(k + 1, j, diff + num)) return true;
            }
            return false;
        }
        return dfs(i + 1, j, diff + 1);
    }

public:
    bool possiblyEquals(string s1, string s2) {
        a = s1; b = s2;
        n = a.size(); m = b.size();
        seen.assign((size_t)(n + 1) * (m + 1) * 2000, 0);
        return dfs(0, 0, 0);
    }
};