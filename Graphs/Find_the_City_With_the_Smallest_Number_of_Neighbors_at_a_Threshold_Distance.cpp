/*
    Approach: Floyd-Warshall Algorithm

    1. Initialize an adjacency distance matrix with infinity and set
       the diagonal elements to 0.

    2. Store the weights of all direct edges in the distance matrix.

    3. Apply the Floyd-Warshall algorithm to find the shortest
       distance between every pair of cities.

    4. For each city, count the number of other cities whose
       shortest distance is less than or equal to distanceThreshold.

    5. Return the city with the minimum number of reachable cities.
       If multiple cities have the same count, return the city
       with the greatest index.

    Time Complexity: O(N^3)
    Space Complexity: O(N^2)
*/

// Code :-


class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {

        // Step 1: Initialize distance matrix with infinity
        vector<vector<int>> dist(n, vector<int>(n, 1e9));

        // Distance from a city to itself is 0
        for(int i = 0; i < n; i++) {
            dist[i][i] = 0;
        }

        // Step 2: Fill the distances of direct edges (undirected graph)
        for(auto it : edges) {
            dist[it[0]][it[1]] = it[2];
            dist[it[1]][it[0]] = it[2];
        }

        // Step 3: Apply Floyd-Warshall algorithm
        for(int via = 0; via < n; via++) {
            for(int i = 0; i < n; i++) {
                for(int j = 0; j < n; j++) {

                    if(dist[i][via] != 1e9 && dist[via][j] != 1e9) {
                        dist[i][j] = min(dist[i][j],
                                         dist[i][via] + dist[via][j]);
                    }
                }
            }
        }

        // Step 4: Count reachable cities for every city
        int result = 0;
        int miniDistance = INT_MAX;

        for(int i = 0; i < n; i++) {
            int count = 0;

            for(int j = 0; j < n; j++) {
                if(i != j && dist[i][j] <= distanceThreshold) {
                    count++;
                }
            }

            // Step 5: Choose minimum count, breaking ties by larger city number
            if(count <= miniDistance) {
                result = i;
                miniDistance = count;
            }
        }

        return result;
    }
};
