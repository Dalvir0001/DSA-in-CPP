
// Making A Large Island
// Difficulty: Hard
// Approach: Disjoint Set Union (DSU) - Union by Size
//
// Idea:
// 1. Connect all adjacent 1s using DSU.
// 2. For every 0, calculate the combined size of its
//    unique neighbouring components.
// 3. Add 1 for the cell being converted from 0 to 1.
// 4. Maintain the maximum island size.

class DisjointSet {
public:
    vector<int> rank, parent, size;

    DisjointSet(int n) {
        rank.resize(n, 0);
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
    int largestIsland(vector<vector<int>>& grid) {
        int n = grid.size();

        DisjointSet ds(n * n);

        // Four-directional movement
        int delRow[] = {-1, 0, 1, 0};
        int delCol[] = {0, 1, 0, -1};

        // Step 1: Connect all adjacent land cells
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {

                if(grid[i][j] == 0) continue;

                for(int k = 0; k < 4; k++) {
                    int nRow = i + delRow[k];
                    int nCol = j + delCol[k];

                    if(nRow >= 0 && nRow < n &&
                       nCol >= 0 && nCol < n &&
                       grid[nRow][nCol] == 1) {

                        ds.unionBySize(i * n + j, nRow * n + nCol);
                    }
                }
            }
        }

        // Step 2: Find the largest existing island
        int ans = *max_element(ds.size.begin(), ds.size.end());

        // Step 3: Try converting each 0 into 1
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {

                if(grid[i][j] == 1) continue;

                unordered_set<int> components;
                int cnt = 0;

                for(int k = 0; k < 4; k++) {
                    int nRow = i + delRow[k];
                    int nCol = j + delCol[k];

                    if(nRow >= 0 && nRow < n &&
                       nCol >= 0 && nCol < n &&
                       grid[nRow][nCol] == 1) {

                        int ult_p = ds.FindPar(nRow * n + nCol);

                        // Count each unique island only once
                        if(components.insert(ult_p).second) {
                            cnt += ds.size[ult_p];
                        }
                    }
                }

                // Include the converted cell
                ans = max(ans, cnt + 1);
            }
        }

        return ans;
    }
};

// Time Complexity: O(N^2 * alpha(N^2))
// Space Complexity: O(N^2)
