class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long A = a, B = b, C = c;
        long long ab = lcm(A, B);
        long long bc = lcm(B, C);
        long long ac = lcm(A, C);
        long long abc = lcm(ab, C);

        long long lo = 1, hi = 2000000000;
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            long long count = mid / A + mid / B + mid / C
                            - mid / ab - mid / bc - mid / ac
                            + mid / abc;
            if (count >= n)
                hi = mid;
            else
                lo = mid + 1;
        }
        return lo;
    }
};