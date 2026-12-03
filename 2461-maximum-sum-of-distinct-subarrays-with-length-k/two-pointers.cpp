class Solution {
public:
    long long maximumSubarraySum(vector<int>& nums, int k) {
        int n = nums.size();
        unordered_map<int, int> count{};

        int kind{};
        long long res{}, sum{};
        for (int i = 0; i < n; i++) {
            sum += nums[i];
            count[nums[i]]++;
            if (count[nums[i]] == 1)
                kind++;

            if (i >= k - 1) {
                if (kind == k)
                    res = max(res, sum);
                sum -= nums[i - k + 1];
                count[nums[i - k + 1]]--;
                if (count[nums[i - k + 1]] == 0)
                    kind--;
            }
        }
        return res;
    }
};