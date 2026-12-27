class UnionFindSet {
public:
    explicit UnionFindSet(int size)
        : count_(size), parent_(size), componentSize_(size, 1),
          weight_(size, 0) {
        for (int i = 0; i < size; i++)
            parent_[i] = i;
    }
    void init(int x, int w) { weight_[x] = w; }
    void connect(int u, int v) {
        u = find(u);
        v = find(v);
        if (u == v)
            return;
        if (componentSize_[u] < componentSize_[v])
            swap(u, v);
        parent_[v] = u;
        componentSize_[u] += componentSize_[v];
        weight_[u] += weight_[v];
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
    int weight(int x) { return weight_[x]; }

private:
    int count_;
    vector<int> parent_;
    vector<int> componentSize_;
    vector<int> weight_;
};

class Solution {
public:
    int findMaxFish(vector<vector<int>>& grid) {
        int n = grid.size(), m = grid[0].size();
        UnionFindSet ufs(n * m);

        auto isOK = [n, m, &grid](int x, int y) {
            return x >= 0 && x < n && y >= 0 && y < m && grid[x][y] != 0;
        };
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (grid[i][j] != 0)
                    ufs.init(i * m + j, grid[i][j]);

        int dx[] = {0, -1};
        int dy[] = {-1, 0};
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (grid[i][j] != 0)
                    for (int k = 0; k < 2; k++) {
                        int x = i + dx[k];
                        int y = j + dy[k];
                        if (isOK(x, y))
                            ufs.connect(x * m + y, i * m + j);
                    }

        int res{};
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                res = max(res, ufs.weight(ufs.find(i * m + j)));
        return res;
    }
};