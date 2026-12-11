class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        vector<int> pre(n + 1, m + 1), suf(n + 1, -1);

        // pre[i]: first free index in t after matching s[0..i-1]; m+1 if impossible
        pre[0] = 0;
        int j = 0;
        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) j++;
            if (j == m) break;          // rest of pre stays m+1
            j++;
            pre[i + 1] = j;
        }

        // suf[i]: start index in t of the greedy right-to-left match of s[i..]; -1 if impossible
        suf[n] = m;
        int k = m - 1;
        for (int i = n - 1; i >= 0; i--) {
            while (k >= 0 && t[k] != s[i]) k--;
            if (k < 0) break;           // rest of suf stays -1
            suf[i] = k;
            k--;
        }

        if (pre[n] <= m) return true;   // already a subsequence
        for (int i = 0; i < n; i++)
            if (pre[i] < suf[i + 1]) return true;
        return false;
    }
};