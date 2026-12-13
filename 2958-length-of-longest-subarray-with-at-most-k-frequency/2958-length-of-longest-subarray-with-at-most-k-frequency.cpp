class Solution {
public:
    int maxSubarrayLength(vector<int>& nums, int k) {
        unordered_map<int, int> count{};
        int n = nums.size(), i{}, j{}, res{};
        while (j < n) {
            count[nums[j]]++;
            while (count[nums[j]] > k) {
                count[nums[i]]--;
                i++;
            }
            res = max(res, j - i + 1);
            j++;
        }
        return res;
    }
};