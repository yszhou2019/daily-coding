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
    vector<bool> areConnected(int n, int threshold,
                              vector<vector<int>>& queries) {
        const int N = 1e5;
        UnionFindSet ufs(n + 1);
        for (int k = threshold + 1; k <= n; k++) {
            int x = k;
            while (x <= n) {
                ufs.connect(k, x);
                x += k;
            }
        }

        vector<bool> res{};
        for (auto& q : queries)
            res.push_back(ufs.isConnected(q[0], q[1]));
        return res;
    }
};