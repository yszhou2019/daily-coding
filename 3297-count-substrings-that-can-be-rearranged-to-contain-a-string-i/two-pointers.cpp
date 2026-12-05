class Solution {
public:
    long long validSubstringCount(string word1, string word2) {
        unordered_map<char, int> count{};
        for (auto c : word2)
            count[c]++;
        int need = count.size();
        unordered_map<char, int> hash{};
        int n = word1.size(), i{}, j{}, kind{};
        long long res{};
        while (j < n) {
            hash[word1[j]]++;
            if (hash[word1[j]] == count[word1[j]])
                kind++;
            while (kind == need) {
                if (hash[word1[i]] == count[word1[i]])
                    kind--;
                hash[word1[i]]--;
                i++;
            }
            res += i;
            j++;
        }
        return res;
    }
};