/*
    Problem: Shortest Path in a Weighted Graph

    Approach:
    1. Use Dijkstra's Algorithm with a Min Heap to find
       the shortest distance from source to all vertices.

    2. Maintain a parent array to store the previous node
       whenever a shorter distance is found.

    3. Start from the destination and traverse the parent
       array backwards until reaching the source.

    4. Reverse the path to obtain the shortest path from
       source to destination.

    Data Structures:
    - Priority Queue (Min Heap)
    - Distance Array
    - Parent Array

    Time Complexity: O((V + E) * log V)
    Space Complexity: O(V + E)

    Note: Dijkstra's Algorithm works with non-negative
          edge weights.
*/
class Solution {
  public:
    vector<int> shortestPath(vector<vector<vector<int>>> &adj, int src, int dest) {

        // Min Heap: {distance, node}
        priority_queue<pair<int, int>,
                       vector<pair<int, int>>,
                       greater<pair<int, int>>> pq;

        int V = adj.size();

        // Parent array for path reconstruction
        vector<int> parent(V + 1);

        for(int i = 1; i <= V; i++)
            parent[i] = i;

        // Initialize distances with infinity
        vector<int> dist(V + 1, 1e9);

        // Start Dijkstra from source
        pq.push({0, src});
        dist[src] = 0;

        while(!pq.empty())
        {
            auto it = pq.top();
            pq.pop();

            int dis = it.first;
            int node = it.second;

            // Skip outdated entries
            if(dis > dist[node])
                continue;

            // Traverse adjacent nodes
            for(auto it : adj[node - 1])
            {
                int adjNode = it[0];
                int adjWeight = it[1];

                // Relaxation
                if(dis + adjWeight < dist[adjNode])
                {
                    dist[adjNode] = dis + adjWeight;

                    // Store parent of adjacent node
                    parent[adjNode] = node;

                    pq.push({dist[adjNode], adjNode});
                }
            }
        }

        // Destination is unreachable
        if(dist[dest] == 1e9)
            return {-1};

        // Reconstruct shortest path
        vector<int> path;
        int node = dest;

        // Traverse from destination to source
        while(parent[node] != node)
        {
            path.push_back(node);
            node = parent[node];
        }

        path.push_back(src);

        // Reverse to get source-to-destination path
        reverse(path.begin(), path.end());

        return path;
    }
};
