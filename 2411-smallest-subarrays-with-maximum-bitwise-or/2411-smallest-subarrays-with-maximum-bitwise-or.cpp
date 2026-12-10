class Solution {
public:
    vector<int> smallestSubarrays(vector<int>& nums) {
        int n = nums.size(), count[32]{};
        auto add = [&count](int num) {
            for (int i = 0; i < 32; i++)
                count[i] += (num >> i) & 1;
        };
        auto remove = [&count](int num) {
            for (int i = 0; i < 32; i++)
                count[i] -= (num >> i) & 1;
        };
        auto shallRemove = [&count](int num) {
            for (int i = 0; i < 32; i++)
                if (count[i] == 1 && (num >> i) & 1)
                    return false;
            return true;
        };
        vector<int> res(n);
        for (int i = n - 1, j = n - 1; i >= 0; i--) {
            add(nums[i]);
            while (j > i && shallRemove(nums[j])) {
                remove(nums[j]);
                j--;
            }
            res[i] = j - i + 1;
        }

        return res;
    }
};