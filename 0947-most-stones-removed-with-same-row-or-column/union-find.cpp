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
        if (v < w) {
            parent_[w] = v;
            componentSize_[v] += componentSize_[w];
        } else {
            parent_[v] = w;
            componentSize_[w] += componentSize_[v];
        }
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
    int removeStones(vector<vector<int>>& stones) {
        int n = stones.size();
        UnionFindSet ufs(n);
        unordered_map<int, int> rowFirst{}, colFirst{};
        for (int i = 0; i < n; i++) {
            int x = stones[i][0];
            int y = stones[i][1];

            if (rowFirst.count(x) == 0)
                rowFirst[x] = i;
            else
                ufs.connect(i, rowFirst[x]);

            if (colFirst.count(y) == 0)
                colFirst[y] = i;
            else
                ufs.connect(i, colFirst[y]);
        }
        return n - ufs.componentCount();
    }
};