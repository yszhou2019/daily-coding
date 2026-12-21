class Solution {
public:
    using ll = long long;
    int maxFrequencyScore(vector<int>& nums, long long k) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        vector<ll> pre(n, 0);
        pre[0] = nums[0];
        for (int i = 1; i < n; i++)
            pre[i] = pre[i - 1] + nums[i];

        auto findCost = [&pre, &nums](int i, int j) -> ll {
            int mid = (i + j) / 2;
            return static_cast<ll>(nums[mid]) * (mid - i + 1) -
                   (pre[mid] - (i == 0 ? 0 : pre[i - 1])) + pre[j] - pre[mid] -
                   static_cast<ll>(nums[mid]) * (j - mid);
        };
        int res{};
        for (int i = 0, j = 0; j < n; j++) {
            while (i < n && findCost(i, j) > k)
                i++;
            res = max(res, j - i + 1);
        }
        return res;
    }
};