class Solution {
    vector<int> parent, sz;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];   // path halving
            x = parent[x];
        }
        return x;
    }

    void unite(int a, int b) {               // a and b must be distinct roots
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        sz.assign(n, 1);

        vector<bool> result;
        result.reserve(requests.size());

        for (auto& req : requests) {
            int ru = find(req[0]);
            int rv = find(req[1]);
            bool ok = true;

            if (ru != rv) {
                for (auto& r : restrictions) {
                    int rx = find(r[0]);
                    int ry = find(r[1]);
                    if ((rx == ru && ry == rv) || (rx == rv && ry == ru)) {
                        ok = false;
                        break;
                    }
                }
                if (ok) unite(ru, rv);
            }
            result.push_back(ok);
        }
        return result;
    }
};