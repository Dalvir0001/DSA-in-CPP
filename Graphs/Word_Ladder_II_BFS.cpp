
/*
    Problem: Word Ladder II
    Difficulty: Hard

    Approach: Breadth-First Search (BFS)

    Intuition:
    - Use a queue to store complete transformation sequences.
    - Generate all possible one-character transformations
      for the last word in each sequence.
    - Use an unordered_set for efficient dictionary lookup.
    - Remove visited words level-wise instead of immediately,
      allowing multiple shortest paths to use the same word.
    - Store all sequences having the minimum length.

    Time Complexity: Depends on the number of generated paths
                      and word transformations.
    Space Complexity: Depends on the number of paths stored
                       in the BFS queue and answer.
*/
// Code :-

class Solution {
public:
    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> st(wordList.begin(), wordList.end());
        queue<vector<string>> q;
        q.push({beginWord});
        vector<string> usedOnLevel;
        usedOnLevel.push_back(beginWord);
        int level = 0;
        vector<vector<string>> ans;
        while(!q.empty())
        {
            vector<string> vec = q.front();
            q.pop();
            if(vec.size() > level)
            {
                level++;
                for(auto it: usedOnLevel)
                {
                    st.erase(it);
                }
            }
            string word = vec.back();
            if(word == endWord)
            {
                if(ans.size() == 0)
                {
                    ans.push_back(vec);
                }
                else if(ans[0].size() == vec.size()){
                    ans.push_back(vec);
                }
            }
            for(int i=0; i<word.size(); i++)
            {
                char original = word[i];
                for(char ch='a'; ch<='z'; ch++)
                {
                    word[i] = ch;
                    if(st.count(word) > 0)
                    {
                        vec.push_back(word);
                        q.push(vec);
                        usedOnLevel.push_back(word);
                        vec.pop_back();
                    }
                }     
                word[i] = original;            
            }
        }
        return ans;
    }
};