class Solution {
public:
    int maxConsecutiveAnswers(string answerKey, int k) {
        int n = answerKey.size();
        int res{};
        unordered_map<char, int> cnt{};
        for (int i = 0, j = 0; j < n; j++) {
            cnt[answerKey[j]]++;
            while (i < n && min(cnt['T'], cnt['F']) > k) {
                cnt[answerKey[i]]--;
                i++;
            }
            res = max(res, j - i + 1);
        }
        return res;
    }
};