class UnionFindSet {
public:
    void init(string& s) {
        if (parent_.count(s))
            return;
        count_++;
        parent_[s] = s;
        componentSize_[s] = 1;
    }
    void connect(string v, string w) {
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
    string find(string v) {
        if (parent_[v] != v)
            parent_[v] = find(parent_[v]);
        return parent_[v];
    }
    bool isConnected(const string& v, const string& w) {
        return find(v) == find(w);
    }
    int componentCount() const { return count_; }
    int componentSize(string v) {
        string root = find(v);
        return componentSize_[root];
    }

private:
    int count_;
    unordered_map<string, string> parent_;
    unordered_map<string, int> componentSize_;
};

class Solution {
public:
    int numSimilarGroups(vector<string>& strs) {
        UnionFindSet ufs{};
        for (auto& s : strs)
            ufs.init(s);

        auto diff = [](string& a, string& b) {
            int res{};
            for (int i = 0; i < a.size(); i++)
                if (a[i] != b[i])
                    res++;
            return res;
        };

        int n = strs.size();
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                if (strs[i] == strs[j] || diff(strs[i], strs[j]) == 2)
                    ufs.connect(strs[i], strs[j]);

        return ufs.componentCount();
    }
};