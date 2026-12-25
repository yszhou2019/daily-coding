class Solution {
public:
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

    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int idx{};
        unordered_map<string, int> email2idx{};
        vector<string> idx2email{};
        for (auto& account : accounts)
            for (int i = 1; i < account.size(); i++)
                if (email2idx.find(account[i]) == email2idx.end()) {
                    email2idx[account[i]] = idx++;
                    idx2email.push_back(account[i]);
                }

        int n = accounts.size(), m = email2idx.size();
        UnionFindSet ufs(m);
        unordered_map<string, string> email2name{};
        unordered_map<int, vector<int>> emailGroups{};

        for (auto& account : accounts) {
            auto& name = account[0];
            auto& rootEmail = account[1];
            email2name[rootEmail] = name;
            for (int i = 1; i < account.size(); i++)
                ufs.connect(email2idx[rootEmail], email2idx[account[i]]);
        }
        for (int i = 0; i < m; i++)
            emailGroups[ufs.find(i)].push_back(i);
        vector<vector<string>> res{};
        for (auto& [rootIdx, emails] : emailGroups) {
            auto& name = email2name[idx2email[rootIdx]];
            vector<string> temp{name};
            for (auto e : emails)
                temp.push_back(idx2email[e]);
            sort(temp.begin() + 1, temp.end());
            res.push_back(move(temp));
        }
        return res;
    }
};