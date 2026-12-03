class Solution {
    vector<int> topo(int cnt, vector<vector<int>>& adj, vector<int>& indeg) {
        vector<int> order;
        queue<int> q;
        for (int i = 0; i < cnt; i++)
            if (indeg[i] == 0) q.push(i);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);
            for (int v : adj[u])
                if (--indeg[v] == 0) q.push(v);
        }
        return order.size() == cnt ? order : vector<int>();
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // Give each group-less item its own group
        for (int i = 0; i < n; i++)
            if (group[i] == -1) group[i] = m++;

        vector<vector<int>> itemAdj(n), groupAdj(m);
        vector<int> itemIn(n, 0), groupIn(m, 0);

        for (int i = 0; i < n; i++) {
            for (int j : beforeItems[i]) {
                itemAdj[j].push_back(i);
                itemIn[i]++;
                if (group[j] != group[i]) {
                    groupAdj[group[j]].push_back(group[i]);
                    groupIn[group[i]]++;
                }
            }
        }

        vector<int> itemOrder = topo(n, itemAdj, itemIn);
        vector<int> groupOrder = topo(m, groupAdj, groupIn);
        if (itemOrder.empty() || groupOrder.empty()) return {};

        // Bucket items by group, preserving item topological order
        vector<vector<int>> bucket(m);
        for (int item : itemOrder) bucket[group[item]].push_back(item);

        vector<int> res;
        for (int g : groupOrder)
            for (int item : bucket[g]) res.push_back(item);
        return res;
    }
};