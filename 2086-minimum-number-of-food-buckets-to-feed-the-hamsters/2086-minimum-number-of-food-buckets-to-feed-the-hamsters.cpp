class Solution {
public:
    int minimumBuckets(string hamsters) {
        int ans = 0, n = hamsters.size();
        for(int i = 0; i < n; i++){
            // cout<<hamsters<<endl;
            if(hamsters[i] == '.' || hamsters[i] == 'D') continue;
            
            if(i > 0 && hamsters[i - 1] == 'D') continue;
            if(i < n - 1 && hamsters[i + 1] == '.'){
                hamsters[i + 1] = 'D';
                ans++;
                continue;
            }
            if(i > 0 && hamsters[i - 1] == '.'){
                hamsters[i - 1] = 'D';
                ans++;
                continue;
            }
            return -1;
        }
        return ans;
    }
};