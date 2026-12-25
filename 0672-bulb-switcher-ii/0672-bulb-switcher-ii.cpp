class Solution {
public:
    int flipLights(int n, int presses) {
        int m = min(n, 3);
        set<int> states;
        for (int mask = 0; mask < 16; mask++) {
            int c = __builtin_popcount(mask);
            if (c > presses || (presses - c) % 2 != 0) continue;

            int state = 0;
            for (int b = 1; b <= m; b++) {
                int flips = 0;
                if (mask & 1) flips++;                       // button 1: all
                if ((mask & 2) && b % 2 == 0) flips++;       // button 2: even
                if ((mask & 4) && b % 2 == 1) flips++;       // button 3: odd
                if ((mask & 8) && (b - 1) % 3 == 0) flips++; // button 4: 3k+1
                state |= (flips & 1) << (b - 1);
            }
            states.insert(state);
        }
        return states.size();
    }
};