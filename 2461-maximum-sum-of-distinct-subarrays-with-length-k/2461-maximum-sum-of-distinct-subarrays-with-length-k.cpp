class Solution {
public:
    long long maximumSubarraySum(vector<int>& nums, int k) {
        int n = nums.size();
        unordered_map<int, int> count{};

        long long res{}, sum{};
        int i{}, j{};
        while (j < n) {
            sum += nums[j];
            count[nums[j]]++;
            while (count[nums[j]] > 1 || j - i + 1 > k) {
                count[nums[i]]--;
                sum -= nums[i];
                i++;
            }
            if (j - i + 1 == k)
                res = max(res, sum);
            j++;
        }
        return res;
    }
};