/*
    Approach: Dijkstra's Algorithm using Priority Queue

    1. Build a directed weighted graph using an adjacency list.
    2. Initialize the distance array with infinity and set
       the source node distance to 0.
    3. Use a min heap to process the node with the smallest
       distance first.
    4. Relax adjacent edges and update shortest distances.
    5. If any node remains unreachable, return -1.
    6. Otherwise, return the maximum shortest distance
       among all nodes.

    Time Complexity: O((V + E) * log V)
    Space Complexity: O(V + E)
*/

// Code :-

class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {

        // Step 1: Create adjacency list
        vector<vector<pair<int,int>>> adj(n + 1);

        for(auto it : times) {
            adj[it[0]].push_back({it[1], it[2]});
        }

        // Step 2: Initialize distance array
        vector<int> dist(n + 1, 1e9);

        // Step 3: Min heap {distance, node}
        priority_queue<pair<int,int>,
                       vector<pair<int,int>>,
                       greater<pair<int,int>>> pq;

        pq.push({0, k});
        dist[k] = 0;

        // Step 4: Apply Dijkstra's algorithm
        while(!pq.empty()) {

            auto it = pq.top();
            pq.pop();

            int wht = it.first;
            int node = it.second;

            if(wht > dist[node]) continue;

            for(auto it : adj[node]) {

                int adjnode = it.first;
                int adjwt = it.second;

                if(wht + adjwt < dist[adjnode]) {

                    dist[adjnode] = wht + adjwt;
                    pq.push({dist[adjnode], adjnode});
                }
            }
        }

        // Step 5: Find maximum shortest distance
        int time = 0;

        for(int i = 1; i <= n; i++) {

            if(dist[i] == 1e9) return -1;

            time = max(time, dist[i]);
        }

        return time;
    }
};
