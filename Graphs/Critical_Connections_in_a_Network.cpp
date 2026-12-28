
/*
    Algorithm: Tarjan's Bridge Finding Algorithm
    Problem: Critical Connections in a Network

    Approach:
    1. Perform DFS traversal of the graph.
    2. Maintain discovery time (tin) and lowest time (low).
    3. Update low values using DFS tree and back edges.
    4. If low[it] > tin[node], the edge is a bridge.
    5. Run DFS from every unvisited node to handle
       disconnected components.

    Time Complexity: O(V + E)
    Space Complexity: O(V + E)
*/

class Solution {
public:
    int timer = 1;

    // DFS to find bridges using discovery and low times
    void dfs(int node, int parent, vector<int> &vis,
             vector<vector<int>> &adj, vector<int> &tin,
             vector<int> &low, vector<vector<int>> &bridges) {

        vis[node] = 1;

        // Initialize discovery time and lowest time
        tin[node] = low[node] = timer;
        timer++;

        for (auto it : adj[node]) {

            // Ignore the edge to parent
            if (it == parent) continue;

            // If the neighbour is not visited
            else if (!vis[it]) {

                dfs(it, node, vis, adj, tin, low, bridges);

                // Update lowest time after DFS
                low[node] = min(low[node], low[it]);

                // Check whether the edge is a bridge
                if (low[it] > tin[node]) {
                    bridges.push_back({node, it});
                }
            }

            // Back edge: update using discovery time
            else {
                low[node] = min(low[node], tin[it]);
            }
        }
    }

    vector<vector<int>> criticalConnections(
        int n, vector<vector<int>>& connections) {

        // Step 1: Build adjacency list
        vector<vector<int>> adj(n);

        for (auto it : connections) {
            adj[it[0]].push_back(it[1]);
            adj[it[1]].push_back(it[0]);
        }

        // Step 2: Initialize arrays
        vector<int> vis(n, 0);
        vector<int> tin(n, 0);
        vector<int> low(n, 0);

        vector<vector<int>> bridges;

        timer = 1;

        // Step 3: DFS for all connected components
        for (int i = 0; i < n; i++) {
            if (!vis[i]) {
                dfs(i, -1, vis, adj, tin, low, bridges);
            }
        }

        return bridges;
    }
};
