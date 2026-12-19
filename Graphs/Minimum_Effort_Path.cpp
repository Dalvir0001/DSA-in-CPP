
/*
Problem: 1631. Path With Minimum Effort

Approach: Dijkstra's Algorithm (Modified)

Description:
Find a path from the top-left cell to the bottom-right cell
such that the maximum absolute difference in heights between
two consecutive cells is minimized.

Algorithm:
1. Use a min priority queue to process cells with minimum effort first.
2. Maintain a 2D distance array to store the minimum effort required
   to reach each cell.
3. Explore all four adjacent directions (Up, Right, Down, Left).
4. Calculate the new effort using:
   newEffort = max(currentEffort, heightDifference).
5. If the new effort is smaller than the previously stored effort,
   update the distance and push the cell into the priority queue.
6. Return the effort when the destination is reached.

Time Complexity: O(N * M * log(N * M))
Space Complexity: O(N * M)
*/

// Code :-


class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int n = heights.size();
        int m = heights[0].size();

        // Min heap: {effort, {row, col}}
        priority_queue<
            pair<int, pair<int, int>>,
            vector<pair<int, pair<int, int>>>,
            greater<pair<int, pair<int, int>>>
        > pq;

        // Minimum effort required to reach each cell
        vector<vector<int>> dist(n, vector<int>(m, 1e9));

        // Four possible directions: Up, Right, Down, Left
        int delRow[] = {-1, 0, 1, 0};
        int delCol[] = {0, 1, 0, -1};

        // Start from the top-left cell with effort 0
        pq.push({0, {0, 0}});
        dist[0][0] = 0;

        while (!pq.empty()) {
            auto it = pq.top();
            pq.pop();

            int ef = it.first;
            int row = it.second.first;
            int col = it.second.second;

            // Destination reached
            if (row == n - 1 && col == m - 1)
                return ef;

            // Explore all four neighbouring cells
            for (int i = 0; i < 4; i++) {
                int nRow = row + delRow[i];
                int nCol = col + delCol[i];

                // Check matrix boundaries
                if (nRow >= 0 && nRow < n &&
                    nCol >= 0 && nCol < m) {

                    // Maximum effort along the new path
                    int nEf = max(
                        ef,
                        abs(heights[row][col] - heights[nRow][nCol])
                    );

                    // Relaxation: update if a better effort is found
                    if (dist[nRow][nCol] > nEf) {
                        dist[nRow][nCol] = nEf;
                        pq.push({nEf, {nRow, nCol}});
                    }
                }
            }
        }

        return 0;
    }
};
