class Solution {
public:
    long long countOfSubstrings(string word, int k) {
        unordered_set<char> vowels{'a', 'e', 'i', 'o', 'u'};
        auto isVowel = [&vowels](char c) {
            return vowels.find(c) != vowels.end();
        };
        int n = word.size(), i{}, j{}, kind{}, num{};
        // preprocess
        vector<int> consecutive(n + 1);
        for (int i = n - 1; i >= 0; i--)
            if (isVowel(word[i]))
                consecutive[i] = consecutive[i + 1] + 1;
            else
                consecutive[i] = 0;
        unordered_map<char, int> count{};
        long long res{};
        while (i < n) {
            while (j < n && (kind != 5 || num < k)) {
                if (isVowel(word[j])) {
                    count[word[j]]++;
                    if (count[word[j]] == 1)
                        kind++;
                } else
                    num++;
                j++;
            }
            if (kind == 5 && num == k)
                res += 1 + consecutive[j];
            if (isVowel(word[i])) {
                count[word[i]]--;
                if (count[word[i]] == 0)
                    kind--;
            } else
                num--;
            i++;
        }
        return res;
    }
};