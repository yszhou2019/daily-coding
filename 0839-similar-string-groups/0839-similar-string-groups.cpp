class UnionFindSet {
public:
    void init(string& s) {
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
    }
    string find(string v) {
        if (parent_[v] != v)
            parent_[v] = find(parent_[v]);
        return parent_[v];
    }
    bool isConnected(string v, string w) { return find(v) == find(w); }
    int componentCount() const { return componentSize_.size(); }
    int componentSize(string v) {
        string root = find(v);
        return componentSize_[root];
    }

private:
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

        unordered_set<string> root{};
        for (auto& s : strs)
            root.insert(ufs.find(s));
        return root.size();
    }
};