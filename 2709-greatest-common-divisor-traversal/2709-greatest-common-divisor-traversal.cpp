class Solution {

    class UnionFindSet {
    public:
        UnionFindSet(uint32_t size) : nums_(size), componentSize_(size,1) {
            for (auto i = 0; i < size; i++)
                nums_[i] = i;
        }

        void connect(int v, int w) {
            v = find(v);
            w = find(w);
            if (v == w)
                return;
    if(componentSize_[v]<componentSize_[w])
    swap(v,w);
    nums_[v]=w;
    componentSize_[w]+=componentSize_[v];
        }

        int find(int v) {
            if (nums_[v] != v)
                nums_[v] = find(nums_[v]);
            return nums_[v];
        }

    private:
        std::vector<int> nums_;
        vector<int> componentSize_;
    };

    std::vector<int> Eratosthenes(int n) {
        std::vector<int> q(n + 1, 0);
        for (int i = 2; i <= std::sqrt(n); i++) {
            if (q[i] == 0) {
                int j = i * 2;
                while (j < n) {
                    q[j] = 1;
                    j += i;
                }
            }
        }
        std::vector<int> primes;
        for (int i = 2; i <= n; i++)
            if (q[i] == 0)
                primes.push_back(i);
        return primes;
    }

public:
    bool canTraverseAllPairs(vector<int>& nums) {
        if (nums.size() == 1)
            return true;
        if (any_of(nums.begin(), nums.end(), [](int num) { return num == 1; }))
            return false;

        const int limit = 1e5;
        UnionFindSet ufs(limit);
        int n = nums.size();
        auto primes = Eratosthenes(sqrt(limit));

        for (auto num : nums) {
            int x = num;
            for (auto p : primes) {
                if (num % p == 0) {
                    ufs.connect(num, p);
                    while (x % p == 0)
                        x /= p;
                }
                if (num < p)
                    break;
            }
            if (x > 1)
                ufs.connect(num, x);
        }

        for (auto num : nums)
            if (ufs.find(num) != ufs.find(nums[0]))
                return false;
        return true;
    }
};