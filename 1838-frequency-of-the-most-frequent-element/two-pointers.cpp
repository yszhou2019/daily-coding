class Solution {
public:
    int maxFrequency(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        long long diff{};
        int res{}, i{}, j{}, prev{nums[0]};
        while (j < n) {
            diff += (long long)(j - i) * (nums[j] - prev);
            prev = nums[j];
            while (diff > k) {
                diff -= prev - nums[i];
                i++;
            }
            res = max(res, j - i + 1);
            j++;
        }

        return res;
    }
};