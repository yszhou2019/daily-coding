class Solution {
public:
    int longestNiceSubarray(vector<int>& nums) {
        int count[32]{};
        auto add = [&count](int num) {
            for (int i = 0; i < 32; i++)
                count[i] += (num >> i) & 1;
        };
        auto remove = [&count](int num) {
            for (int i = 0; i < 32; i++)
                count[i] -= (num >> i) & 1;
        };
        auto valid = [&count]() {
            for (int i = 0; i < 32; i++)
                if (count[i] > 1)
                    return false;
            return true;
        };

        int n = nums.size();
        int i{}, j{}, res{};
        while (j < n) {
            add(nums[j]);
            while (!valid()) {
                remove(nums[i]);
                i++;
            }
            res = max(res, j - i + 1);
            j++;
        }
        return res;
    }
};