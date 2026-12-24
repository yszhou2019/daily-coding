class Solution {
public:
    class UnionFindSet {
    public:
        UnionFindSet(int size) : size_(size), nums_(size) {
            for (auto i = 0; i < size; i++)
                nums_[i] = i;
        }

        void connect(int v, int w) {
            v = find(v);
            w = find(w);
            if (v == w)
                return;
            if (v < w) {
                nums_[w] = v;
            } else {
                nums_[v] = w;
            }
            size_--;
        }

        int find(int v) {
            if (nums_[v] != v)
                nums_[v] = find(nums_[v]);
            return nums_[v];
        }

        bool isConnected(int v, int w) { return find(v) == find(w); }

        int size() const { return size_; }

    private:
        int size_;
        vector<int> nums_;
    };

    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = isConnected.size();
        UnionFindSet ufs(n);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < i; j++)
                if (isConnected[i][j])
                    ufs.connect(i, j);
        return ufs.size();
    }
};