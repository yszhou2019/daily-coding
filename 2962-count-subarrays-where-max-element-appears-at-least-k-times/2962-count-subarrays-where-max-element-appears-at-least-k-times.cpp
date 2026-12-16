class Solution {
public:
    long long countSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        int val = *max_element(nums.begin(), nums.end()), cnt{};
        long long res{};
        for (int i = 0, j = 0; j < n; j++) {
            if (nums[j] == val)
                cnt++;
            while (cnt >= k) {
                if (nums[i] == val)
                    cnt--;
                i++;
            }
            res += i;
        }
        return res;
    }
};