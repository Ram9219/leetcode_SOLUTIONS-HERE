class DSU {
public:
    vector<int> rank, parent;
    DSU(int n) {
        rank.resize(n + 1, 0);
        parent.resize(n + 1);
        iota(begin(parent), end(parent), 0);
    }
    int find(int node) {
        if (node == parent[node])
            return node;
        return parent[node] = find(parent[node]);
    }

    bool unite(int u, int v) {
        int pu = find(u);
        int pv = find(v);
        if (pu == pv)
            return false;
        if (rank[pu] < rank[pv]) {
            parent[pu] = pv;
        } else if (rank[pv] < rank[pu]) {
            parent[pv] = pu;
        } else {
            parent[pv] = pu;
            rank[pu]++;
        }
        return true;
    }
};

class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        // restrictions xi , and yi cannot be freinds either directly or
        // inderectly request is person a-->b (a,b)
        vector<bool> ans;
        DSU ds(n);
        for (auto& req : requests) {
            int u = req[0];
            int v = req[1];
            int pu = ds.find(u);
            int pv = ds.find(v);
            bool flag = true;
            for (auto& r : restrictions) {
                int px = ds.find(r[0]);
                int py = ds.find(r[1]);
                if ((px == pu && pv == py) || (py == pu && px == pv)) {
                    flag = false;
                    break;
                }
            }
            if (flag) {
                ds.unite(u, v);
            }
            ans.push_back(flag);
        }
        return ans;
    }
};