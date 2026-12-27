class UnionFindSet {
public:
    explicit UnionFindSet(int size)
        : count_(size), parent_(size), componentSize_(size, 1) {
        for (int i = 0; i < size; i++)
            parent_[i] = i;
    }
    void connect(int u, int v) {
        u = find(u);
        v = find(v);
        if (u == v)
            return;
        if (componentSize_[u] < componentSize_[v])
            swap(u, v);
        parent_[v] = u;
        componentSize_[u] += componentSize_[v];
        count_--;
    }
    int find(int x) {
        if (parent_[x] != x)
            parent_[x] = find(parent_[x]);
        return parent_[x];
    }
    bool isConnected(int u, int v) { return find(u) == find(v); }
    int componentCount() const { return count_; }
    int componentSize(int x) {
        int root = find(x);
        return componentSize_[root];
    }

private:
    int count_;
    vector<int> parent_;
    vector<int> componentSize_;
};

vector<int> Eratosthenes(int n) {
    vector<int> q(n + 1, 0);
    for (int i = 2; i <= sqrt(n); i++) {
        if (q[i] == 0) {
            int j = i * 2;
            while (j < n) {
                q[j] = 1;
                j += i;
            }
        }
    }
    vector<int> primes{};
    for (int i = 2; i <= n; i++)
        if (q[i] == 0)
            primes.push_back(i);
    return primes;
}

class Solution {
public:
    int largestComponentSize(vector<int>& nums) {
        const int N = 1e5;
        UnionFindSet ufs(N + 1);
        auto primes = Eratosthenes(sqrt(N));

        for (auto num : nums) {
            int x = num;
            for (auto p : primes) {
                if (p > x)
                    break;
                if (x % p == 0) {
                    ufs.connect(num, p);
                    while (x % p == 0)
                        x /= p;
                }
            }
            if (x > 1)
                ufs.connect(num, x);
        }

        unordered_map<int, int> group{};
        for (auto num : nums)
            group[ufs.find(num)]++;
        int res{};
        for (auto [root, occ] : group)
            res = max(res, occ);
        return res;
    }
};