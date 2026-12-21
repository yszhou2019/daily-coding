class Solution {
public:
    using PIC = pair<int, char>;
    int characterReplacement(string s, int k) {
        priority_queue<PIC, vector<PIC>, less<>> pq{};
        unordered_map<char, int> count{};
        int n = s.size(), res{};
        for (int i = 0, j = 0; j < n; j++) {
            count[s[j]]++;
            pq.push({count[s[j]], s[j]});
            while (1) {
                auto [f, c] = pq.top();
                if (count[c] != f) {
                    pq.pop();
                    continue;
                }
                if (j - i + 1 - f > k) {
                    count[s[i]]--;
                    i++;
                    pq.push({count[s[i]], s[i]});
                } else
                    break;
            }
            res = max(res, j - i + 1);
        }
        return res;
    }
};