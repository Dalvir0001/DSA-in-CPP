/*
    Problem: Number of Islands II

    Approach: Disjoint Set Union (DSU)

    Description:
    Given an initially water-filled n x m grid, we are given
    operations that convert specific water cells into land.
    After each operation, return the total number of islands.

    Algorithm:
    1. Use a visited matrix to track land cells.
    2. For every operation, convert the given cell into land.
    3. Increment the island count.
    4. Check all four neighbouring cells (Up, Right, Down, Left).
    5. If a neighbouring cell is land and belongs to a
       different component, merge them using DSU.
    6. Decrement the island count after every successful union.
    7. Store the island count after each operation.

    2D to 1D Mapping:
    index = row * m + col

    Time Complexity: O(n*m + K * alpha(n*m))
    Space Complexity: O(n*m)

    K = Number of operations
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
    vector<int> numOfIslands(int n, int m, vector<vector<int>> &operators) {
        DisjointSet ds(n*m);
        vector<vector<int>> vis(n, vector<int>(m,0));
        vector<int> ans;
        int delRow[] = {-1, 0, 1, 0};
        int delCol[] = {0, 1, 0, -1};
        int cnt = 0;
        for(auto it: operators)
        {
            int row = it[0];
            int col = it[1];
            
            if(vis[row][col] == 1) {
                ans.push_back(cnt);
                continue;
            }
            vis[row][col] = 1;
            cnt ++;
            for(int i=0; i<4; i++)
            {
                int nRow = row + delRow[i];
                int nCol = col + delCol[i];
                if(nRow < n && nCol < m && nRow>=0 && nCol>=0 && vis[nRow][nCol] == 1)
                {
                    if(ds.FindPar(row*m+col) != ds.FindPar(nRow*m+nCol)){
                    ds.unionByRank(row*m+col, nRow*m+nCol);
                    cnt--;
                    }
                }
            }
            ans.push_back(cnt);
        }
        return ans;
    }
};