/*
Approach: Breadth-First Search (BFS)

1. Treat every number from 0 to 999 as a node in an implicit graph.
2. From the current number, generate next states by multiplying it
   with every element of the given array and taking modulo 1000.
3. Use a queue to explore states level by level.
4. Maintain a distance array to store the minimum steps required
   to reach each number.
5. Since BFS explores level by level, the first time we reach
   the destination, we get the minimum number of operations.
6. If the destination is never reached, return -1.

Time Complexity: O(1000 * N)
Space Complexity: O(1000)

*/

// Code :-


class Solution {
public:
    int minSteps(vector<int>& arr, int start, int end) {

        if(start == end) return 0;

        queue<pair<int, int>> q;
        vector<int> dist(1000, 1e9);

        q.push({start, 0});
        dist[start] = 0;

        while(!q.empty()) {
            auto it = q.front();
            q.pop();

            int currentNo = it.first;
            int steps = it.second;

            for(int x : arr) {
                int next = (currentNo * x) % 1000;

                if(steps + 1 < dist[next]) {

                    if(next == end)
                        return steps + 1;

                    dist[next] = steps + 1;
                    q.push({next, steps + 1});
                }
            }
        }

        return -1;
    }
};
