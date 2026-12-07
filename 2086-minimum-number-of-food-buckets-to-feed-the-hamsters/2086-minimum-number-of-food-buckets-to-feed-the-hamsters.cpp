class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size(), count = 0;
        for (int i = 0; i < n; i++) {
            if (hamsters[i] != 'H') continue;

            if (i + 1 < n && hamsters[i + 1] == '.') {
                count++;
                i += 2;                      // bucket at i+1 also feeds i+2
            } else if (i > 0 && hamsters[i - 1] == '.') {
                count++;                     // bucket at i-1
            } else {
                return -1;
            }
        }
        return count;
    }
};