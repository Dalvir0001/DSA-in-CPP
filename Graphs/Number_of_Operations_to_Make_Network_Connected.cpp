/*
    Problem: Number of Operations to Make Network Connected

    Approach:
    - Use Disjoint Set Union (DSU) to track connected components.
    - Apply Union by Rank to merge two components efficiently.
    - Use Path Compression to optimize Find operations.
    - Count the number of connected components.
    - Minimum operations required = Components - 1.

    Optimization:
    - If connections < n - 1, return -1 because there
      are insufficient cables to connect all computers.

    Time Complexity: O(M * α(N) + N * α(N))
    Space Complexity: O(N)

    Topics: Graph, DSU, Union by Rank, Path Compression
*/

// Code :-

class DisjointSet {
public:
    vector<int> rank, parent, size;

    DisjointSet(int n) {
        rank.resize(n, 0);
        parent.resize(n);
        size.resize(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int FindPar(int node) {
        if (node == parent[node]) return node;

        return parent[node] = FindPar(parent[node]);
    }

    void unionByRank(int u, int v) {
        int ult_u = FindPar(u);
        int ult_v = FindPar(v);

        if (ult_u == ult_v) return;

        if (rank[ult_u] < rank[ult_v]) {
            parent[ult_u] = ult_v;
        }
        else if (rank[ult_v] < rank[ult_u]) {
            parent[ult_v] = ult_u;
        }
        else {
            parent[ult_v] = ult_u;
            rank[ult_u]++;
        }
    }
};

class Solution {
public:
    int makeConnected(int n, vector<vector<int>>& connections) {

        // Not enough cables to connect all computers
        if (connections.size() < n - 1) return -1;

        DisjointSet ds(n);

        // Connect computers using DSU
        for (auto& it : connections) {
            ds.unionByRank(it[0], it[1]);
        }

        // Count connected components
        int cnt = 0;

        for (int i = 0; i < n; i++) {
            if (ds.FindPar(i) == i) {
                cnt++;
            }
        }

        // Minimum operations = components - 1
        return cnt - 1;
    }
};
