class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adjList;
        unordered_map<int, int> degDiff;
        for(int i = 0; i < pairs.size(); i++){
            auto& pair = pairs[i];
            degDiff[pair[0]]++;
            degDiff[pair[1]]--;
            adjList[pair[0]].push_back(pair[1]);
        }
        int s = pairs[0][0];
        for(auto [curr, deg] : degDiff){
            if(deg == 1){
                s = curr;
                break;
            }
        }
        vector<int> st{s}, path;
        while (!st.empty()) {
            int u = st.back();
            auto& nb = adjList[u];
            if (!nb.empty()) {
                st.push_back(nb.back());
                nb.pop_back();
            } else {
                // dead end: add to path
                path.push_back(u);
                st.pop_back();
            }
        }
        reverse(path.begin(), path.end());

        vector<vector<int>> ans;
        ans.reserve(pairs.size());
        for (int i = 0; i + 1 < (int)path.size(); i++)
            ans.push_back({path[i], path[i + 1]});
        return ans;
    }
};