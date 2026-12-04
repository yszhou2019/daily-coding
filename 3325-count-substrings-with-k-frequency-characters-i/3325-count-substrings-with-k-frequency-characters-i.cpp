class Solution {
public:
    int numberOfSubstrings(string s, int k) {
        int n = s.size();
        unordered_map<char, int> count{};
        int res{}, i{}, j{};
        while (j < n) {
            count[s[j]]++;
            while (count[s[j]] >= k) {
                count[s[i]]--;
                i++;
            }
            res += j - i + 1;
            j++;
        }
        return n * (n + 1) / 2 - res;
    }
};