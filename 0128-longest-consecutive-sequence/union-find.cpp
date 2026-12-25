class UnionFindSet {
public:
    UnionFindSet(int size)
        : count_(size), parent_(size), componentSize_(size, 1) {
        for (auto i = 0; i < size; i++)
            parent_[i] = i;
    }

    void connect(int v, int w) {
        v = find(v);
        w = find(w);
        if (v == w)
            return;
        if (componentSize_[v] < componentSize_[w])
            swap(v, w);
        parent_[w] = v;
        componentSize_[v] += componentSize_[w];
        count_--;
    }

    int find(int v) {
        if (parent_[v] != v)
            parent_[v] = find(parent_[v]);
        return parent_[v];
    }

    bool isConnected(int v, int w) { return find(v) == find(w); }

    int componentCount() const { return count_; }

    int componentSize(int v) {
        int root = find(v);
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
        for (auto v : nums)
            if (val2idx.count(v) == 0)
                val2idx[v] = idx++;

        int n = val2idx.size();
        UnionFindSet ufs(n);
        for (auto [num, i] : val2idx) {
            if (val2idx.count(num - 1))
                ufs.connect(val2idx[num], val2idx[num - 1]);
            if (val2idx.count(num + 1))
                ufs.connect(val2idx[num], val2idx[num + 1]);
        }

        int res{};
        for (int i = 0; i < n; i++)
            res = max(res, ufs.componentSize(i));
        return res;
    }
};