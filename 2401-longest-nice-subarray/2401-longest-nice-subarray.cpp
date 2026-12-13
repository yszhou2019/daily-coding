class Solution {
public:
    int longestNiceSubarray(vector<int>& nums) {
        int n = nums.size();
        int res{}, count{};
        for (int i = 0, j = 0; i < n; i++) {
            while (j < n && (count & nums[j]) == 0) {
                count |= nums[j];
                j++;
            }
            res = max(res, j - i);
            count ^= nums[i];
        }
        return res;
    }
};