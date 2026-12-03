class Solution {
public:
    long long countGood(vector<int>& nums, int k) {
        unordered_map<int, int> count{};
        int n = nums.size(), i{}, j{};
        long long res{}, pairs{};
        while (j < n) {
            count[nums[j]]++;
            pairs += count[nums[j]] - 1;

            while (pairs >= k) {
                count[nums[i]]--;
                pairs -= count[nums[i]];
                i++;
            }
            res += i;

            j++;
        }
        return res;
    }
};