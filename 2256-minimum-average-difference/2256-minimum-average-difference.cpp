class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        vector<long long> postSum(n + 1, 0);
        for(int i = n - 1; i >= 0; i--) postSum[i] = postSum[i + 1] + nums[i];
        long long sum = 0LL;
        int ans = abs(postSum[0]/n), ind = n - 1;
        for(int i = 0; i < n - 1; i++){
            sum += nums[i];
            // cout<<sum<<" "<<postSum[i + 1]<<endl;
            int curr = abs(postSum[i + 1]/(n - i - 1) - sum/(i + 1));
            if(curr < ans){
                ans = curr;
                ind = i;
            } else if(curr == ans && ind > i) ind = i;
        }
        return ind;
    }
};