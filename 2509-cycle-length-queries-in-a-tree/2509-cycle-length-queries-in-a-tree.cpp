class Solution {
public:
    vector<int> cycleLengthQueries(int n, vector<vector<int>>& queries) {
        vector<int> res;

        for (auto& q : queries) {
            auto path1 = findPath(q[0]);
            auto path2 = findPath(q[1]);
            int i = path1.size() - 1, j = path2.size() - 1;
            while (i >= 0 && j >= 0 && path1[i] == path2[j]) {
                i--;
                j--;
            }
            res.push_back(i + j + 3);
        }

        return res;
    }

    vector<int> findPath(int val) {
        vector<int> res{};
        while (val) {
            res.push_back(val);
            val /= 2;
        }
        return res;
    }
};