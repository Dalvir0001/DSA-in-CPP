// Find All Groups of Farmland
// Difficulty: Medium
// Approach: BFS (Breadth First Search)
//
// Traverse the matrix and identify unvisited farmland cells.
// Use BFS to visit all four-directionally connected farmland cells.
// Maintain maximum row and column indices to determine the
// bottom-right corner of each rectangular farmland group.
//
// Time Complexity: O(n * m)
// Space Complexity: O(n * m)

// Code :-

class Solution {
public:
    void bfs(vector<vector<int>> &land, vector<int> &ref, vector<vector<bool>> &vis, int i, int j)
    {
        vis[i][j] = true;
        int delRow[] = {-1, 0, 1, 0};
        int delCol[] = {0, 1, 0, -1};
        int n = land.size();
        int m = land[0].size();
        int maxrow = i;
        int maxcol = j;
        queue<pair<int,int>> q;
        q.push({i,j});
        while(!q.empty())
        {
            int row = q.front().first;
            int col = q.front().second;
            q.pop();
            for(int i=0; i<4; i++)
            {
                int nRow = delRow[i] + row;
                int nCol = delCol[i] + col;
                if(nRow<n && nRow>=0 && nCol<m && nCol>=0 && !vis[nRow][nCol] && land[nRow][nCol] == 1)
                {
                    vis[nRow][nCol] = true;
                    q.push({nRow, nCol});
                    maxrow = max(maxrow, nRow);
                    maxcol = max(maxcol, nCol);
                }
            }
        }
        ref.push_back(maxrow);
        ref.push_back(maxcol);
    }
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        vector<vector<int>> ans;
        int n = land.size();
        int m = land[0].size();
        vector<vector<bool>> vis(n, vector<bool>(m, false));
        for(int i=0; i<n; i++)
        {
            for(int j=0; j<m; j++)
            {
                if(land[i][j] == 1 && !vis[i][j])
                {
                    vector<int> ref;
                    ref.push_back(i);
                    ref.push_back(j);
                    bfs(land, ref, vis, i, j);
                    ans.push_back(ref);
                }
            }
        }
        return ans;
    }
};