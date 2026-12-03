class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int n = s.size();
        unordered_map<char, int> hash{};
        int res{}, i{-1};
        for (int j = 0; j < n; j++) {
            if (auto it = hash.find(s[j]); it != hash.end())
                i = max(i, it->second);
            hash[s[j]] = j;
            res = max(res, j - i);
        }
        return res;
    }
};