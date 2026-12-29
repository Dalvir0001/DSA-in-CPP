
/*
    Problem: Articulation Points
    Algorithm: Tarjan's Algorithm (DFS)

    Description:
    An articulation point (or cut vertex) is a vertex
    whose removal increases the number of connected
    components in the graph.

    Approach:
    1. Use DFS to traverse the graph.
    2. Maintain two arrays:
       - tin[]: Discovery time of each node.
       - low[]: Lowest discovery time reachable from
                the node using DFS tree edges and at most
                one back edge.
    3. For every DFS child, update low[node].
    4. A non-root node is an articulation point if:
       low[child] >= tin[node]
    5. A root node is an articulation point if it has
       more than one DFS child.

    Time Complexity: O(V + E)
    Space Complexity: O(V + E)
*/

// Code :-


class Solution {
public:
    int timer = 0;

    void dfs(int node, int parent, int tin[], int low[],
             vector<int> &vis, vector<int> &mark,
             vector<vector<int>> &adj) {

        vis[node] = 1;
        tin[node] = low[node] = timer;
        timer++;

        int child = 0;

        for(auto it : adj[node]) {

            if(it == parent) continue;

            else if(!vis[it]) {

                dfs(it, node, tin, low, vis, mark, adj);

                low[node] = min(low[node], low[it]);

                // Articulation point condition
                if(low[it] >= tin[node] && parent != -1) {
                    mark[node] = 1;
                }

                child++;
            }
            else {
                low[node] = min(low[node], tin[it]);
            }
        }

        // Root node condition
        if(child > 1 && parent == -1) {
            mark[node] = 1;
        }
    }

    vector<int> articulationPoints(int V, vector<vector<int>>& edges) {

        vector<vector<int>> adj(V);

        for(auto it : edges) {
            adj[it[0]].push_back(it[1]);
            adj[it[1]].push_back(it[0]);
        }

        vector<int> vis(V, 0);
        vector<int> mark(V, 0);

        int tin[V];
        int low[V];

        for(int i = 0; i < V; i++) {
            if(!vis[i]) {
                dfs(i, -1, tin, low, vis, mark, adj);
            }
        }

        vector<int> ans;

        for(int i = 0; i < V; i++) {
            if(mark[i] == 1) {
                ans.push_back(i);
            }
        }

        if(ans.empty()) return {-1};

        return ans;
    }
};
