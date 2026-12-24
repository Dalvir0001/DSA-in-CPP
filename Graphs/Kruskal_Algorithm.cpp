/*
    Algorithm: Kruskal's Algorithm
    Topic: Minimum Spanning Tree (MST)
    Approach: Greedy + Disjoint Set Union (DSU)

    Steps:
    1. Store all edges in the form {weight, {u, v}}.
    2. Sort all edges in ascending order of weight.
    3. Initialize Disjoint Set with each node as its own parent.
    4. Traverse edges in sorted order.
    5. If two nodes belong to different components:
       - Include the edge in MST.
       - Add its weight to MST sum.
       - Merge both components using Union by Rank.
    6. Return the total MST weight.

    DSU Optimizations:
    - Path Compression
    - Union by Rank

    Time Complexity: O(E log E)
    Space Complexity: O(V + E)
*/

class DisjointSet {
    vector<int> rank, parent, size;

public:
    DisjointSet(int n) {
        rank.resize(n, 0);
        parent.resize(n);
        size.resize(n);

        for(int i = 0; i < n; i++) {
            parent[i] = i;
            size[i] = 1;
        }
    }

    // Find ultimate parent with path compression
    int FindPar(int node) {
        if(node == parent[node]) return node;
        return parent[node] = FindPar(parent[node]);
    }

    // Merge two components using Union by Rank
    void unionByRank(int u, int v) {
        int ult_u = FindPar(u);
        int ult_v = FindPar(v);

        if(ult_u == ult_v) return;

        if(rank[ult_u] < rank[ult_v]) {
            parent[ult_u] = ult_v;
        }
        else if(rank[ult_v] < rank[ult_u]) {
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
    int kruskalsMST(int V, vector<vector<int>>& edges) {

        // Store edges as {weight, {u, v}}
        vector<pair<int, pair<int, int>>> edge;

        for(auto it : edges) {
            edge.push_back({it[2], {it[0], it[1]}});
        }

        // Initialize Disjoint Set
        DisjointSet ds(V);

        // Sort edges by increasing weight
        sort(edge.begin(), edge.end());

        int mstWt = 0;

        // Process edges in increasing order of weight
        for(auto it : edge) {
            int wt = it.first;
            int u = it.second.first;
            int v = it.second.second;

            // Include edge only if it doesn't form a cycle
            if(ds.FindPar(u) != ds.FindPar(v)) {
                mstWt += wt;
                ds.unionByRank(u, v);
            }
        }

        return mstWt;
    }
};