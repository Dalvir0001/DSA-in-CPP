
/*
    Algorithm: Kosaraju's Algorithm
    Problem: Find All Strongly Connected Components (SCCs)

    Approach:
    1. Perform DFS on the original graph.
    2. Push nodes into a stack after completing their DFS.
    3. Reverse all edges to create the transpose graph.
    4. Process nodes in decreasing order of finishing time.
    5. Perform DFS on the transpose graph.
    6. Store each SCC in a separate vector.
    7. Sort nodes within each SCC and sort all SCCs.

    Time Complexity: O(V + E + V log V)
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

    // Second DFS: Collect nodes belonging to an SCC
    void dfs2(int node, vector<int> &vis,
              vector<vector<int>>& adj, vector<int> &temp) {

        temp.push_back(node);
        vis[node] = 1;

        for (auto it : adj[node]) {
            if (!vis[it]) {
                dfs2(it, vis, adj, temp);
            }
        }
    }

    vector<vector<int>> findSCC(vector<vector<int>>& adj) {

        int n = adj.size();
        vector<int> vis(n, 0);
        stack<int> st;

        // Step 1: DFS on the original graph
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

        // Step 3: Find all SCCs
        vector<vector<int>> ans;

        while (!st.empty()) {
            int node = st.top();
            st.pop();

            if (!vis[node]) {
                vector<int> temp;

                dfs2(node, vis, adjT, temp);

                ans.push_back(temp);
            }
        }

        // Step 4: Sort nodes inside each SCC
        for (auto &component : ans) {
            sort(component.begin(), component.end());
        }

        // Step 5: Sort SCCs lexicographically
        sort(ans.begin(), ans.end());

        return ans;
    }
};
