
/*
    Algorithm: Kosaraju's Algorithm
    Problem: Count Strongly Connected Components (SCCs)
    
    Approach:
    1. Perform DFS on the original graph and push nodes
       into a stack according to finishing time.
    2. Reverse all edges to create the transpose graph.
    3. Process nodes in decreasing order of finishing time.
    4. Perform DFS on the transpose graph.
       Each new DFS traversal represents one SCC.

    Time Complexity: O(V + E)
    Space Complexity: O(V + E)
*/

class Solution {
public:
    // First DFS: Store nodes according to finishing time
    void dfs(int node, vector<int> &vis,
             vector<vector<int>>& adj, stack<int> &st) {

        vis[node] = 1;

        for (auto it : adj[node]) {
            if (!vis[it]) {
                dfs(it, vis, adj, st);
            }
        }

        st.push(node);
    }

    // Second DFS: Traverse the transpose graph
    void dfs2(int node, vector<int> &vis,
              vector<vector<int>>& adj) {

        vis[node] = 1;

        for (auto it : adj[node]) {
            if (!vis[it]) {
                dfs2(it, vis, adj);
            }
        }
    }

    int countSCC(vector<vector<int>>& adj) {

        int n = adj.size();
        vector<int> vis(n, 0);
        stack<int> st;

        // Step 1: Perform DFS and fill the stack
        for (int i = 0; i < n; i++) {
            if (!vis[i]) {
                dfs(i, vis, adj, st);
            }
        }

        // Step 2: Create the transpose graph
        vector<vector<int>> adjT(n);

        for (int i = 0; i < n; i++) {
            vis[i] = 0;

            for (auto it : adj[i]) {
                adjT[it].push_back(i);
            }
        }

        // Step 3: Count SCCs using DFS on transpose graph
        int scc = 0;

        while (!st.empty()) {
            int node = st.top();
            st.pop();

            if (!vis[node]) {
                scc++;
                dfs2(node, vis, adjT);
            }
        }

        return scc;
    }
};
