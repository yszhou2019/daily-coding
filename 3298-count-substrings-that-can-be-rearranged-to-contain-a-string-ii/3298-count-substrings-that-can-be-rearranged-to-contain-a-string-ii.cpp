class Solution {
public:
    long long validSubstringCount(string word1, string word2) {
        unordered_map<char, int> table{}, count{};
        for (auto c : word2)
            table[c]++;
        int need = table.size(), i{}, j{}, kind{};
        int n = word1.size();
        long long res{};
        while (j < n) {
            count[word1[j]]++;
            if (count[word1[j]] == table[word1[j]])
                kind++;
            while (kind == need) {
                if (count[word1[i]] == table[word1[i]])
                    kind--;
                count[word1[i]]--;
                i++;
            }
            res += i;
            j++;
        }
        return res;
    }
};