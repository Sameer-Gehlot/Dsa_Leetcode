class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> freq(26, 0);
        for (char c : s) freq[c - 'a']++;

        vector<int> f;
        for (int x : freq) if (x > 0) f.push_back(x);
        sort(f.begin(), f.end());

        int d = f.size();
        int ans = 0;
        for (int i = 0; i < d - k; i++) ans += f[i];
        return ans;
    }
};
