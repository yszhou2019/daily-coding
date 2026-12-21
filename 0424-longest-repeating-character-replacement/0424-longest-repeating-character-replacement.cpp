class Solution {
public:
    int characterReplacement(string s, int k) {
        vector<int> count(26, 0);
        int res{}, n = s.size();
        for (int i = 0, j = 0; j < n; j++) {
            count[s[j] - 'A']++;
            while (j - i + 1 - *max_element(count.begin(), count.end()) > k) {
                count[s[i] - 'A']--;
                i++;
            }
            res = max(res, j - i + 1);
        }
        return res;
    }
};