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

    bool equationsPossible(vector<string>& equations) {
        UnionFindSet ufs(30);
        // one pass
        for (auto& s : equations)
            if (s[1] == '=')
                ufs.connect(s[0] - 'a', s[3] - 'a');
        // two pass
        for (auto& s : equations)
            if (s[1] == '!' && ufs.isConnected(s[0] - 'a', s[3] - 'a'))
                return false;
        return true;
    }
};