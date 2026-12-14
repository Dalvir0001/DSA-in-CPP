
/*
    Problem: Dijkstra's Algorithm
    Approach: Using Set (Ordered Set)

    Description:
    Find the shortest distance from the source vertex
    to all other vertices in a weighted graph.

    Data Structures:
    - Set (Stores {distance, node} in sorted order)
    - Adjacency List
    - Distance Array

    Time Complexity: O((V + E) * log V)
    Space Complexity: O(V + E)

    Note: Works only with non-negative edge weights.
*/

class Solution {
  public:
    vector<int> dijkstra(vector<vector<vector<int>>> &adj, int src) {

        set<pair<int,int>> st;

        int V = adj.size();

        // Initialize distances with infinity
        vector<int> dist(V);

        for(int i = 0; i < V; i++) {
            dist[i] = 1e9;
        }

        // Insert source node with distance 0
        st.insert({0, src});
        dist[src] = 0;

        while(!st.empty()) {

            // Get node with minimum distance
            auto it = *(st.begin());

            int dis = it.first;
            int node = it.second;

            st.erase(it);

            // Traverse adjacent nodes
            for(auto it : adj[node]) {

                int adjnode = it[0];
                int adjWeight = it[1];

                // Relaxation
                if(dis + adjWeight < dist[adjnode]) {

                    // Remove previous entry if it exists
                    if(dist[adjnode] != 1e9) {
                        st.erase({dist[adjnode], adjnode});
                    }

                    // Update shortest distance
                    dist[adjnode] = dis + adjWeight;

                    // Insert updated distance
                    st.insert({dist[adjnode], adjnode});
                }
            }
        }

        return dist;
    }
};
