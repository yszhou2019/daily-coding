class Solution {
public:
    string minWindow(string s, string t) {
        int m = s.size();
        int n = t.size();

        // preprocessor
        unordered_map<char, int> need{};
        for (auto c : t)
            need[c]++;
        int tot = need.size();

        int i{}, j{}, len{INT_MAX}, start{}, count{};
        unordered_map<char, int> hash{};
        while (j < m) {
            if (need.count(s[j])) {
                hash[s[j]]++;
                if (hash[s[j]] == need[s[j]])
                    count++;
            }
            while (count == tot) {
                if (j - i + 1 < len) {
                    len = j - i + 1;
                    start = i;
                }
                if (need.count(s[i])) {
                    if (hash[s[i]] == need[s[i]])
                        count--;
                    hash[s[i]]--;
                }
                i++;
            }
            j++;
        }
        return len == INT_MAX ? "" : s.substr(start, len);
    }
};