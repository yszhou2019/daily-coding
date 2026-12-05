class Solution {
public:
    int subarraysWithKDistinct(vector<int>& nums, int k) {
        return atMost(nums, k) - atMost(nums, k - 1);
    }

    int atMost(vector<int>& nums, int k) {
        unordered_map<int, int> count{};
        int n = nums.size(), i{}, j{}, res{};
        while (j < n) {
            count[nums[j]]++;
            while (count.size() > k) {
                count[nums[i]]--;
                if (count[nums[i]] == 0)
                    count.erase(nums[i]);
                i++;
            }
            res += j - i + 1;
            j++;
        }
        return res;
    }
};