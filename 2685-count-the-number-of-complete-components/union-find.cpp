class UnionFindSet {
public:
    explicit UnionFindSet(int size)
        : count_(size), parent_(size), componentSize_(size, 1),
          edges_(size, 0) {
        for (int i = 0; i < size; i++)
            parent_[i] = i;
    }
    void connect(int u, int v) {
        u = find(u);
        v = find(v);
        if (u == v) {
            edges_[u]++; // new
            return;
        }
        if (componentSize_[u] < componentSize_[v])
            swap(u, v);
        parent_[v] = u;
        componentSize_[u] += componentSize_[v];
        edges_[u] += edges_[v] + 1;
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
    int edges(int x) { return edges_[x]; }

private:
    int count_;
    vector<int> parent_;
    vector<int> componentSize_;
    vector<int> edges_;
};

class Solution {
public:
    int countCompleteComponents(int n, vector<vector<int>>& edges) {
        UnionFindSet ufs(n);
        for (auto& e : edges)
            ufs.connect(e[0], e[1]);

        unordered_set<int> group{};
        for (int i = 0; i < n; i++)
            group.insert(ufs.find(i));
        int res{};
        for (auto x : group)
            if (int v = ufs.componentSize(x); v * (v - 1) / 2 == ufs.edges(x))
                res++;
        return res;
    }
};