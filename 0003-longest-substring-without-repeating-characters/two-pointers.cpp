class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int n = s.size();
        unordered_map<char, int> count{};
        int res{}, i{}, j{};
        while (j < n) {
            count[s[j]]++;
            while (count[s[j]] > 1) {
                count[s[i]]--;
                i++;
            }
            res = max(res, j - i + 1);
            j++;
        }
        return res;
    }
};