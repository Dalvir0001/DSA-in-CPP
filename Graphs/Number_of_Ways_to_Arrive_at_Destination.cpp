/*
Number of Ways to Arrive at Destination

Approach: Dijkstra's Algorithm + Path Counting

Logic:
1. Use Dijkstra to calculate the shortest distance.
2. Maintain ways[i] to count shortest paths to node i.
3. If a shorter path is found:
   - Update distance.
   - Copy ways from the previous node.
4. If an equal shortest path is found:
   - Add the number of ways.
5. Return ways[n-1].

Time Complexity: O((V + E) * log V)
Space Complexity: O(V + E)
*/

// Code :-

class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        const int MOD = 1e9 + 7;
        vector<vector<pair<int,int>>> adj(n);
        for(auto it: roads)
        {
            int u = it[0];
            int v = it[1];
            int w = it[2];
            adj[u].push_back({v,w});
            adj[v].push_back({u, w});
        }
        vector<long long> dist(n, LLONG_MAX);
        vector<int> ways(n,0);
        priority_queue<pair<long long, int>,vector<pair<long long, int>>,greater<pair<long long, int>>> pq;
        // {dist , node}
        pq.push({0,0});
        dist[0] = 0;
        ways[0] = 1;
        while(!pq.empty())
        {
            long long dis = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            for(auto it : adj[u])
            {
                int v = it.first;
                int adjWt = it.second;
                if(dis + adjWt < dist[v])
                {
                    dist[v] = dis + adjWt;
                    pq.push({dis+adjWt, v});
                    ways[v] = ways[u];
                }
                else if(dis + adjWt == dist[v])
                {
                    ways[v] = (ways[v] + ways[u]) % MOD;
                }
            }
        }
        return ways[n-1];
    }
};