
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        const int INF = m + 1;

        // pre[i]: minimum exclusive ending index in t
        // required to match s[0...i-1]
        vector<int> pre(n + 1, INF);
        pre[0] = 0;

        int j = 0;

        // Find the earliest possible prefix matches
        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) {
                j++;
            }

            if (j == m) break;

            j++;
            pre[i + 1] = j;
        }

        // If s is already a subsequence of t
        if (pre[n] <= m) return true;

        // suf[i]: latest starting index in t
        // that can match s[i...n-1]
        vector<int> suf(n + 1, -1);
        suf[n] = m;

        j = m - 1;

        // Find the latest possible suffix matches
        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) {
                j--;
            }

            if (j < 0) break;

            suf[i] = j;
            j--;
        }

        // Try replacing each character of s
        for (int i = 0; i < n; i++) {
            // Check if there is an available position in t
            // between the matched prefix and suffix
            if (pre[i] <= m &&
                suf[i + 1] >= 0 &&
                pre[i] < suf[i + 1]) {
                return true;
            }
        }

        return false;
    }
};
