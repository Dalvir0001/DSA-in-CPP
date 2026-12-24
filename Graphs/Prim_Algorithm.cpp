/*
Approach: Prim's Algorithm (Greedy + Priority Queue)

1. Start from node 0 and push {0, 0} into a min heap.
2. Always pick the edge with the minimum weight.
3. If the node is already visited, skip it.
4. Otherwise, mark it visited and add its weight to the MST sum.
5. Push all unvisited adjacent nodes into the priority queue.
6. Repeat until the priority queue becomes empty.

Time Complexity: O(E log E)
Space Complexity: O(V + E)
*/

// Code :-

class Solution {
  public:
    int primMST(vector<vector<vector<int>>> &adj) {

        int n = adj.size();

        // Track visited nodes
        vector<int> vis(n, 0);

        // Min heap: {weight, node}
        priority_queue<
            pair<int, int>,
            vector<pair<int, int>>,
            greater<pair<int, int>>
        > pq;

        int sum = 0;

        // Start from node 0 with weight 0
        pq.push({0, 0});

        while(!pq.empty())
        {
            auto it = pq.top();
            pq.pop();

            int wt = it.first;
            int node = it.second;

            // Skip already visited nodes
            if(vis[node] == 1) continue;

            // Include node in MST
            vis[node] = 1;
            sum += wt;

            // Explore adjacent nodes
            for(auto it : adj[node])
            {
                int adjWt = it[1];
                int adjNode = it[0];

                if(vis[adjNode] != 1)
                {
                    pq.push({adjWt, adjNode});
                }
            }
        }

        return sum;
    }
};