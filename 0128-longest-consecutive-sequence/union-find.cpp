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

class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_map<int, int> val2idx{};
        int idx{};
        for (auto num : nums)
            if (val2idx.count(num) == 0)
                val2idx[num] = idx++;

        int n = val2idx.size();
        UnionFindSet ufs(n);
        for (auto [num, index] : val2idx) {
            if (val2idx.count(num - 1))
                ufs.connect(index, val2idx[num - 1]);
            if (val2idx.count(num + 1))
                ufs.connect(index, val2idx[num + 1]);
        }

        int res{};
        for (int i = 0; i < n; i++)
            res = max(res, ufs.componentSize(i));
        return res;
    }
};