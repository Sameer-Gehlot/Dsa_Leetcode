class Solution {
    long long sumMax(const vector<long long>& a) {
        int n = a.size();
        long long total = 0;
        vector<int> st;   // indices with non-increasing values
        for (int i = 0; i <= n; i++) {
            // i == n acts as a sentinel that flushes the stack
            while (!st.empty() && (i == n || a[st.back()] < a[i])) {
                int j = st.back(); st.pop_back();
                long long left = j - (st.empty() ? -1 : st.back());
                long long right = i - j;
                total += a[j] * left * right;
            }
            st.push_back(i);
        }
        return total;
    }

public:
    long long subArrayRanges(vector<int>& nums) {
        vector<long long> a(nums.begin(), nums.end()), b;
        for (long long x : a) b.push_back(-x);
        return sumMax(a) + sumMax(b);
    }
};