class Solution {
public:
    int countCompleteSubstrings(string word, int k) {
        int n = word.size();
        int res{};
        for (int i = 0; i < n;) {
            int j = i + 1;
            while (j < n && abs(word[j - 1] - word[j]) <= 2)
                j++;
            res += helper(word.substr(i, j - i), k);
            i = j;
        }
        return res;
    }

    int helper(string word, int k) {
        unordered_set<char> Set(word.begin(), word.end());
        int kinds = Set.size(), res{}, n = word.size();
        for (int t = 1; t <= kinds; t++) {
            int len = t * k;
            vector<int> freq(26, 0);
            for (int i = 0; i < n; i++) {
                freq[word[i] - 'a']++;
                if (i >= len - 1) {
                    if (check(freq, k))
                        res++;
                    freq[word[i - len + 1] - 'a']--;
                }
            }
        }
        return res;
    }

    bool check(vector<int>& freq, int k) {
        for (auto x : freq)
            if (x != 0 && x != k)
                return false;
        return true;
    }
};