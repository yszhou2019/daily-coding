class Solution {
public:
    using ll = long long;
    int medianOfUniquenessArray(vector<int>& nums) {
        ll n = nums.size();
        ll tot = n * (n + 1) / 2;
        ll half = (tot + 1) / 2;
        int l = 1, r = n;
        while (l < r) {
            int mid = (l + r) / 2;
            if (atMost(nums, mid) >= half)
                r = mid;
            else
                l = mid + 1;
        }
        return l;
    }

    ll atMost(vector<int>& nums, int k) {
        int n = nums.size(), i{}, j{}, kind{};
        ll res{};
        unordered_map<int, int> count{};
        while (j < n) {
            count[nums[j]]++;
            if (count[nums[j]] == 1)
                kind++;
            while (kind > k) {
                count[nums[i]]--;
                if (count[nums[i]] == 0)
                    kind--;
                i++;
            }
            res += j - i + 1;
            j++;
        }
        return res;
    }
};