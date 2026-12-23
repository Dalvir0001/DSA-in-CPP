/*
Problem: Swim in Rising Water

Approach: Dijkstra's Algorithm (Min Heap)

Explanation:
- Start from the top-left cell (0,0).
- Use a min priority queue to process the cell with the minimum required water level.
- Explore all four adjacent directions (Up, Right, Down, Left).
- The minimum water level required to reach a neighbour is the maximum of the current water level and the neighbour's elevation.
- Update the distance if a smaller water level is found.
- Return the minimum water level when the bottom-right cell is reached.

Time Complexity: O(N^2 * log(N^2))
Space Complexity: O(N^2)
*/
// Code :-

class Solution {
public:
    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size();

        vector<vector<int>> dist(n, vector<int>(n, 1e9));

        // Min-heap: {minimum water level, {row, col}}
        priority_queue<
            pair<int, pair<int, int>>,
            vector<pair<int, pair<int, int>>>,
            greater<pair<int, pair<int, int>>>
        > pq;

        // Four directions: Up, Right, Down, Left
        int delRow[] = {-1, 0, 1, 0};
        int delCol[] = {0, 1, 0, -1};

        // Start from the top-left cell
        pq.push({grid[0][0], {0, 0}});
        dist[0][0] = grid[0][0];

        while (!pq.empty()) {
            auto it = pq.top();
            pq.pop();

            int dis = it.first;
            int row = it.second.first;
            int col = it.second.second;

            // Destination reached
            if (row == n - 1 && col == n - 1)
                return dis;

            for (int i = 0; i < 4; i++) {
                int nRow = row + delRow[i];
                int nCol = col + delCol[i];

                // Check grid boundaries
                if (nRow >= 0 && nRow < n &&
                    nCol >= 0 && nCol < n) {

                    // Minimum water level required
                    int newTime = max(dis, grid[nRow][nCol]);

                    if (newTime < dist[nRow][nCol]) {
                        dist[nRow][nCol] = newTime;

                        pq.push({newTime, {nRow, nCol}});
                    }
                }
            }
        }

        return -1;
    }
};
