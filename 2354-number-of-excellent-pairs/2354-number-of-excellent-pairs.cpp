class Solution {
public:
    long long countExcellentPairs(vector<int>& nums, int k) {
        unordered_set<int> uniqueNum(nums.begin(), nums.end());
        vector<int> count{};
        for (auto e : uniqueNum)
            count.push_back(__builtin_popcount(e));
        sort(count.begin(), count.end());
        int n = count.size();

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