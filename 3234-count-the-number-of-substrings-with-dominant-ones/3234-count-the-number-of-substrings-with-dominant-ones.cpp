class Solution {
public:
    int numberOfSubstrings(string s) {
        int n = s.size();
        vector<int> consecutive(n + 1, 0);
        for (int i = n - 1; i >= 0; i--)
            if (s[i] == '1')
                consecutive[i] = consecutive[i + 1] + 1;

        int res{};
        for (int i = 0; i < n;) {
            if (s[i] == '1') {
                res += consecutive[i] * (consecutive[i] + 1) / 2;
                i += consecutive[i];
            } else
                i++;
        }
        for (int m = 1; m <= 200; m++) {
            int i{}, j{}, count[2]{};
            while (i < n) {
                while (j < n && count[0] != m) {
                    count[s[j] - '0']++;
                    j++;
                }
                if (count[0] == m) {
                    int need = m * m - count[1];
                    if (need <= 0)
                        res += 1 + consecutive[j];
                    else if (need <= consecutive[j])
                        res += 1 + consecutive[j] - need;
                }
                count[s[i] - '0']--;
                i++;
            }
        }
        return res;
    }
};