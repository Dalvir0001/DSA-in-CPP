
/*
    Problem: Dijkstra's Algorithm
    Approach: Using Priority Queue (Min Heap)

    Description:
    Find the shortest distance from the source vertex
    to all other vertices in a weighted graph.

    Data Structure:
    - Priority Queue (Min Heap)
    - Adjacency List
    - Distance Array

    Time Complexity: O((V + E) * log V)
    Space Complexity: O(V + E)

    Note: Works only with non-negative edge weights.
*/

class Solution {
  public:
    vector<int> dijkstra(vector<vector<vector<int>>> &adj, int src) {

        int V = adj.size();

        // Min Heap: {distance, node}
        priority_queue<pair<int,int>,
                       vector<pair<int,int>>,
                       greater<pair<int,int>>> pq;

        // Initialize distances with infinity
        vector<int> dist(V, 1e9);

        dist[src] = 0;
        pq.push({0, src});

        while(!pq.empty()) {

            int dis = pq.top().first;
            int node = pq.top().second;

            pq.pop();

            // Skip outdated entries
            if(dis > dist[node]) continue;

            // Traverse adjacent nodes
            for(auto it : adj[node]) {

                int edgeWeight = it[1];
                int adjNode = it[0];

                // Relaxation
                if(dis + edgeWeight < dist[adjNode]) {

                    dist[adjNode] = dis + edgeWeight;

                    pq.push({dist[adjNode], adjNode});
                }
            }
        }

        return dist;
    }
};
