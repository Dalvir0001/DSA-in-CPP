
/*
Shortest Path in Binary Matrix

Approach: Breadth First Search (BFS)

1. Start BFS from cell (0,0) with distance 1.
2. Explore all 8 possible directions.
3. Visit only valid cells containing 0.
4. Use the distance matrix to track visited cells.
5. Return the shortest distance to the bottom-right cell.
6. If the destination cannot be reached, return -1.

Time Complexity: O(N^2)
Space Complexity: O(N^2)
*/

class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {

        int n = grid.size();

        // Check if source or destination is blocked
        if(grid[0][0] == 1 || grid[n-1][n-1] == 1)
            return -1;

        queue<pair<int, pair<int, int>>> q;

        // Distance matrix
        vector<vector<int>> dist(n, vector<int>(n, 1e9));

        // Start BFS from (0,0)
        q.push({1, {0, 0}});
        dist[0][0] = 1;

        // All 8 possible directions
        int delRow[] = {-1, -1, 0, 1, 1, 1, 0, -1};
        int delCol[] = {0, 1, 1, 1, 0, -1, -1, -1};

        while(!q.empty()) {

            auto it = q.front();
            q.pop();

            int dis = it.first;
            int row = it.second.first;
            int col = it.second.second;

            // Destination reached
            if(row == n-1 && col == n-1)
                return dis;

            // Explore all 8 neighbours
            for(int i = 0; i < 8; i++) {

                int nRow = row + delRow[i];
                int nCol = col + delCol[i];

                // Check boundaries, blocked cells and visited status
                if(nRow >= 0 && nRow < n &&
                   nCol >= 0 && nCol < n &&
                   grid[nRow][nCol] == 0 &&
                   dist[nRow][nCol] == 1e9) {

                    dist[nRow][nCol] = dis + 1;
                    q.push({dis + 1, {nRow, nCol}});
                }
            }
        }

        return -1;
    }
};
