
/*
Problem: Accounts Merge
Difficulty: Medium

Approach: Disjoint Set Union (DSU)

1. Treat each account as a separate DSU node.
2. Use an unordered_map to store emails and their
   corresponding account indices.
3. If an email appears in multiple accounts, merge
   those accounts using Union by Rank.
4. Find the ultimate parent of each account.
5. Group emails according to their ultimate parent
   using a set to maintain sorted and unique emails.
6. Build the final answer using the account name
   and its sorted emails.

Time Complexity: Approximately O(M log M + M * α(N))
Space Complexity: O(M + N)

Where:
N = Number of accounts
M = Total number of emails
α(N) = Inverse Ackermann function
*/

// Code :-
class DisjointSet {
public:
    vector<int> rank, parent, size;

    DisjointSet(int n) {
        rank.resize(n, 0);
        parent.resize(n);
        size.resize(n);

        for(int i = 0; i < n; i++) {
            parent[i] = i;
            size[i] = 1;
        }
    }

    // Find ultimate parent with path compression
    int FindPar(int node) {
        if(node == parent[node]) return node;

        return parent[node] = FindPar(parent[node]);
    }

    // Merge two components using union by rank
    void unionByRank(int u, int v) {
        int ult_u = FindPar(u);
        int ult_v = FindPar(v);

        if(ult_u == ult_v) return;

        if(rank[ult_u] < rank[ult_v]) {
            parent[ult_u] = ult_v;
        }
        else if(rank[ult_v] < rank[ult_u]) {
            parent[ult_v] = ult_u;
        }
        else {
            parent[ult_v] = ult_u;
            rank[ult_u]++;
        }
    }
};

class Solution {
public:
    vector<vector<string>> accountsMerge(
        vector<vector<string>>& accounts
    ) {
        int n = accounts.size();

        DisjointSet ds(n);
        unordered_map<string, int> mp;

        // Step 1: Connect accounts sharing common emails
        for(int i = 0; i < n; i++) {
            for(int j = 1; j < accounts[i].size(); j++) {

                string email = accounts[i][j];

                if(mp.find(email) != mp.end()) {
                    ds.unionByRank(i, mp[email]);
                }

                mp[email] = i;
            }
        }

        // Step 2: Group emails according to ultimate parent
        vector<set<string>> merged(n);

        for(int i = 0; i < n; i++) {
            int par = ds.FindPar(i);

            for(int j = 1; j < accounts[i].size(); j++) {
                merged[par].insert(accounts[i][j]);
            }
        }

        // Step 3: Construct the final merged accounts
        vector<vector<string>> ans;

        for(int i = 0; i < n; i++) {

            if(merged[i].empty()) continue;

            vector<string> temp;
            temp.push_back(accounts[i][0]);

            for(auto email : merged[i]) {
                temp.push_back(email);
            }

            ans.push_back(temp);
        }

        return ans;
    }
};
