class Solution {
public:
    long long countExcellentPairs(vector<int>& nums, int k) {
        // dedup
        sort(nums.begin(), nums.end());
        nums.erase(unique(nums.begin(), nums.end()), nums.end());
        int n = nums.size();
        vector<int> count(n, 0);
        transform(nums.begin(), nums.end(), count.begin(),
                  [](int a) { return __builtin_popcount(a); });
        sort(count.begin(), count.end());

        long long res{};
        for (int i = 0, j = n - 1; j >= 0; j--) {
            while (i < j && count[j] + count[i] < k)
                i++;
            if (i < j && count[j] + count[i] >= k)
                res += 2 * (j - i);
            if (2 * count[j] >= k)
                res += 1;
        }
        return res;
    }
};