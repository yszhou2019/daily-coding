class Solution {
public:
    int takeCharacters(string s, int k) {
        unordered_map<char, int> tot{};
        for (auto c : s)
            tot[c]++;
        for (auto c : {'a', 'b', 'c'})
            if (tot[c] < k)
                return -1;
        int n = s.size();
        unordered_map<char, int> count{};
        int res{}, i{}, j{};
        while (j < n) {
            count[s[j]]++;
            while (count[s[j]] > tot[s[j]] - k) {
                count[s[i]]--;
                i++;
            }
            bool holds{true};
            for (auto c : {'a', 'b', 'c'})
                if (count[c] > tot[c] - k)
                    holds = false;
            if (holds)
                res = max(res, j - i + 1);
            j++;
        }
        return n - res;
    }
};