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
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        UnionFindSet ufs(n);
        for (auto& p : pairs)
            ufs.connect(p[0], p[1]);

        unordered_map<int, vector<int>> group{};
        for (int i = 0; i < n; i++)
            group[ufs.find(i)].push_back(i);

        for (auto& [root, vertices] : group) {
            string temp{};
            for (auto v : vertices)
                temp.push_back(s[v]);
            sort(temp.begin(), temp.end());
            int i{};
            for (auto v : vertices)
                s[v] = temp[i++];
        }
        return s;
    }
};