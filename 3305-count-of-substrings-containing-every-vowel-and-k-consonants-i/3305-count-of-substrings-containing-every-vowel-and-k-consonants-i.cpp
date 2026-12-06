class Solution {
public:
    int countOfSubstrings(string word, int k) {
        unordered_set<char> vowel{'a', 'e', 'i', 'o', 'u'};
        auto isVowel = [&vowel](char c) {
            return vowel.find(c) != vowel.end();
        };

        int n = word.size();
        vector<int> consecutive(n + 1, 0);
        for (int i = n - 1; i >= 0; i--)
            if (isVowel(word[i]))
                consecutive[i] = consecutive[i + 1] + 1;

        unordered_map<char, int> count{};
        int i{}, j{}, res{}, need{};
        while (i < n) {
            while (j < n && (count.size() < 5 || need < k)) {
                if (isVowel(word[j]))
                    count[word[j]]++;
                else
                    need++;
                j++;
            }
            if (count.size() == 5 && need == k)
                res += 1 + consecutive[j];
            if (isVowel(word[i])) {
                count[word[i]]--;
                if (count[word[i]] == 0)
                    count.erase(word[i]);
            } else
                need--;
            i++;
        }
        return res;
    }
};