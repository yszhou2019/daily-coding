class Solution {
public:
    int longestEqualSubarray(vector<int>& nums, int k) {
        unordered_map<int, vector<int>> dict{};
        for (int i = 0; i < nums.size(); i++)
            dict[nums[i]].push_back(i);

        int res{};
        for (auto& [val, pos] : dict) {
            cout << val << " : ";
            for (auto e : pos)
                cout << e << ' ';
            cout << endl;
        }
        for (auto& [val, pos] : dict) {
            int cost{}, prev{pos[0] - 1};
            for (int i = 0, j = 0; j < pos.size(); j++) {
                cost += pos[j] - prev - 1;
                prev = pos[j];
                while (i < j && cost > k) {
                    cost -= pos[i + 1] - pos[i] - 1;
                    i++;
                }
                res = max(res, j - i + 1);
            }
        }
        return res;
    }
};