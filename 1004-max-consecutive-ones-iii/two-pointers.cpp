class Solution {
public:
    int longestOnes(vector<int>& nums, int k) {
        int n = nums.size();
        int res{}, cnt[2]{};
        for (int i = 0, j = 0; j < n; j++) {
            cnt[nums[j]]++;
            while (i < n && cnt[0] > k) {
                cnt[nums[i]]--;
                i++;
            }
            res = max(res, j - i + 1);
        }
        return res;
    }
};