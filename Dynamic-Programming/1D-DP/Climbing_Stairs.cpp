
/*
Problem: Climbing Stairs
Approach: Dynamic Programming - Memoization (Top-Down)

Explanation:
- We can climb either 1 step or 2 steps at a time.
- To reach step n, we can come from step n-1 or n-2.
- Therefore, dp[n] = dp[n-1] + dp[n-2].
- Memoization stores previously calculated results
  to avoid repeated recursive calls.

Time Complexity: O(n)
Space Complexity: O(n) + O(n) recursion stack
*/

class Solution {
public:
    int solve(int n, vector<int>& dp) {

        // Base cases
        if(n == 0 || n == 1) return 1;

        // Return stored result if already calculated
        if(dp[n] != -1) return dp[n];

        // Calculate and store the result
        return dp[n] = solve(n-1, dp) + solve(n-2, dp);
    }

    int climbStairs(int n) {
        vector<int> dp(n+1, -1);
        return solve(n, dp);
    }
};
