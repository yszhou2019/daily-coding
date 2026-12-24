class Solution {
public:
    class UnionFindSet {
    public:
        UnionFindSet(int size) : nums_(size) {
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
        }

        int find(int v) {
            if (nums_[v] != v)
                nums_[v] = find(nums_[v]);
            return nums_[v];
        }

    private:
        vector<int> nums_;
    };

    bool validPath(int n, vector<vector<int>>& edges, int source,
                   int destination) {
        UnionFindSet ufs(n);
        for (auto& e : edges)
            ufs.connect(e[0], e[1]);
        return ufs.find(source) == ufs.find(destination);
    }
};