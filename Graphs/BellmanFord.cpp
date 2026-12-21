
/*
    Problem: Bellman-Ford Algorithm

    Approach:
    1. Initialize the distance of all vertices to infinity and source
       vertex distance to 0.
    2. Relax all edges V-1 times to calculate the shortest distances.
    3. During relaxation, update dist[v] if dist[u] + wt is smaller
       than the current distance of v.
    4. Perform one additional iteration to detect a negative weight cycle.
    5. If any distance can still be reduced, a negative cycle exists
       and return {-1}.
    6. Otherwise, return the shortest distance array.

    Time Complexity: O(V * E)
    Space Complexity: O(V)

    Key Points:
    - Supports negative edge weights.
    - Detects reachable negative weight cycles.
    - Works for directed and undirected graphs.
*/

// Code :-


class Solution {
public:
    vector<int> bellmanFord(int V, vector<vector<int>>& edges, int src) {
        
        // Initialize distances
        vector<int> dist(V, 1e8);
        dist[src] = 0;

        // Relax all edges V-1 times
        for (int i = 0; i < V - 1; i++) {
            
            for (auto it : edges) {
                int u = it[0];
                int v = it[1];
                int wt = it[2];

                // Relaxation condition
                if (dist[u] != 1e8 && dist[u] + wt < dist[v]) {
                    dist[v] = dist[u] + wt;
                }
            }
        }

        // Check for negative weight cycle
        for (auto it : edges) {
            int u = it[0];
            int v = it[1];
            int wt = it[2];

            if (dist[u] != 1e8 && dist[u] + wt < dist[v]) {
                return {-1};
            }
        }

        return dist;
    }
};
