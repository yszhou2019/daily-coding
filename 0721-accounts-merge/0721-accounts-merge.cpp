class Solution {
public:
    class UnionFindSet {
    public:
        void init(string& a) { parent_[a] = a; }
        void connect(string a, string b) {
            a = find(a);
            b = find(b);
            if (a == b)
                return;
            if (a < b)
                parent_[b] = a;
            else
                parent_[a] = b;
        }
        string& find(string& a) {
            if (parent_[a] != a)
                parent_[a] = find(parent_[a]);
            return parent_[a];
        }

    private:
        unordered_map<string, string> parent_;
    };
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        UnionFindSet ufs{};
        for (int i = 0; i < accounts.size(); i++)
            for (int j = 1; j < accounts[i].size(); j++)
                ufs.init(accounts[i][j]);

        for (int i = 0; i < accounts.size(); i++)
            for (int j = 2; j < accounts[i].size(); j++)
                ufs.connect(accounts[i][1], accounts[i][j]);

        unordered_map<string, set<string>> group{};
        unordered_map<string, string> email2name{};
        for (int i = 0; i < accounts.size(); i++) {
            email2name[ufs.find(accounts[i][1])] = accounts[i][0];
            for (int j = 1; j < accounts[i].size(); j++)
                group[ufs.find(accounts[i][j])].insert(accounts[i][j]);
        }

        vector<vector<string>> res{};
        for (auto& [root, emails] : group) {
            vector<string> temp{email2name[root]};
            for (auto& e : emails)
                temp.push_back(e);
            res.push_back(move(temp));
        }
        return res;
    }
};