// Problem: Most Stones Removed with Same Row or Column
// Difficulty: Medium
// Approach: Disjoint Set Union (DSU) - Union by Size

class DisjointSet {
public:
    vector<int> parent, size;

    DisjointSet(int n) {
        parent.resize(n);
        size.resize(n, 1);

        for(int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    // Find ultimate parent with path compression
    int FindPar(int node) {
        if(node == parent[node]) return node;
        return parent[node] = FindPar(parent[node]);
    }

    // Union by Size
    void unionBySize(int u, int v) {
        int ult_u = FindPar(u);
        int ult_v = FindPar(v);

        if(ult_u == ult_v) return;

        if(size[ult_u] < size[ult_v]) {
            parent[ult_u] = ult_v;
            size[ult_v] += size[ult_u];
        }
        else {
            parent[ult_v] = ult_u;
            size[ult_u] += size[ult_v];
        }
    }
};

class Solution {
public:
    int removeStones(vector<vector<int>>& stones) {
        int n = stones.size();

        int maxRow = 0;
        int maxCol = 0;

        // Find maximum row and column coordinates
        for(auto it : stones) {
            maxRow = max(maxRow, it[0]);
            maxCol = max(maxCol, it[1]);
        }

        // Separate row and column nodes using an offset
        DisjointSet ds(maxRow + maxCol + 2);

        // Track only nodes that are actually used
        unordered_set<int> stonesNodes;

        // Connect row and column nodes for every stone
        for(auto it : stones) {
            int nodeRow = it[0];
            int nodeCol = it[1] + maxRow + 1;

            ds.unionBySize(nodeRow, nodeCol);

            stonesNodes.insert(nodeRow);
            stonesNodes.insert(nodeCol);
        }

        // Count connected components
        int cnt = 0;

        for(auto node : stonesNodes) {
            if(ds.FindPar(node) == node) {
                cnt++;
            }
        }

        // Maximum removable stones = Total stones - Components
        return n - cnt;
    }
};

// Time Complexity: O(N * alpha(N)) expected
// Space Complexity: O(N + maxRow + maxCol)