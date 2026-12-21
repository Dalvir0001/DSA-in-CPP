/*
    Problem: Floyd Warshall Algorithm

    Approach:
    - Uses Dynamic Programming to find shortest distances between all pairs of vertices.
    - Considers every vertex as an intermediate vertex.
    - Updates dist[i][j] if going through the intermediate vertex
      gives a shorter path.
    - Checks for unreachable vertices before updating distances.

    Time Complexity: O(V^3)
    Space Complexity: O(1) - In-place modification
*/

// Code :-

class Solution {
  public:
    void floydWarshall(vector<vector<int>> &dist) {
        int n = dist.size();
        for(int via = 0; via < n; via++)
        {
            for(int i=0; i<n; i++)
            {
                for(int j=0; j<n ; j++)
                {
                    if(dist[i][via] != 1e8 && dist[via][j] != 1e8)
                    {
                        dist[i][j] = min(dist[i][j],dist[i][via] + dist[via][j]);
                    }
                }
            }
        }
    }
};