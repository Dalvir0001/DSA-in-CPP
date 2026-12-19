
/*
Cheapest Flights Within K Stops

Approach: Modified BFS (Level-wise Traversal)

Description:
Find the cheapest price from the source city to the destination
city using at most K stops.

Algorithm:
1. Build a weighted directed adjacency list from the flights array.
2. Use a queue to store {stops, {node, distance}}.
3. Initialize the source city with price 0.
4. Process each state from the queue.
5. If the number of stops exceeds K, skip that state.
6. Explore all adjacent cities and calculate the new price.
7. Update the price and push the new state into the queue
   if a cheaper route is found within the stop limit.
8. Return -1 if the destination is unreachable.

Time Complexity: O(K * E) approximately
Space Complexity: O(V + E)

Where:
V = Number of cities
E = Number of flights
*/

class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<vector<pair<int,int>>> adj(n);

        for(auto it : flights) {
            int u = it[0];
            int v = it[1];
            int wt = it[2];

            adj[u].push_back({v, wt});
        }

        queue<pair<int,pair<int,int>>> q;

        vector<int> price(n, 1e9);

        q.push({0, {src, 0}});
        price[src] = 0;

        while(!q.empty()) {
            auto it = q.front();

            int stops = it.first;
            int node = it.second.first;
            int dis = it.second.second;

            q.pop();

            if(stops > k) continue;

            for(auto it : adj[node]) {
                int adjNode = it.first;
                int adjWht = it.second;

                if((adjWht + dis) < price[adjNode] && stops <= k) {
                    price[adjNode] = adjWht + dis;

                    q.push({stops + 1, {adjNode, price[adjNode]}});
                }
            }
        }

        if(price[dst] == 1e9) return -1;

        return price[dst];
    }
};
