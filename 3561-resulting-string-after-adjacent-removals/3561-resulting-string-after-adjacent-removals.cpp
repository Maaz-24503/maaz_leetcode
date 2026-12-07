class Solution {
public:
    string resultingString(string s) {
        int n = s.size();
        function<bool(char, char)> isAdj = [](char a, char b) -> bool {
            return ((int) abs(a - b)) == 1 || ((int) abs(a - b)) == 25; 
        };
        vector<char> ans;
        for(int i = 0; i < n; i++){
            if(ans.size() == 0) ans.push_back(s[i]);
            else if(isAdj(ans.back(), s[i])){
                ans.pop_back();
                continue;
            } else {
                ans.push_back(s[i]);
            }
        }
        return string(ans.begin(), ans.end());
    }
};