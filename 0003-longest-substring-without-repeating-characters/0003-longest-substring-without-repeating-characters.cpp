class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int n = s.size();
        unordered_map<char, int> hash{};
        int i{-1}, res{};
        for (int j = 0; j < n; j++) {
            if (auto it = hash.find(s[j]); it != hash.end())
                i = max(i, it->second);
            res = max(res, j - i);
            hash[s[j]] = j;
        }
        return res;
    }
};