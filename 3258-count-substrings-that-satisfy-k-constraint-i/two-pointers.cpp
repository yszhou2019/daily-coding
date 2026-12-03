class Solution {
public:
    int countKConstraintSubstrings(string s, int k) {
        int count[2], kind{};
        int n = s.size(), i{}, j{}, res{};
        while (j < n) {
            {
                int idx = s[j] - '0';
                count[idx]++;
                if (count[idx] == k + 1)
                    kind++;
            }

            while (kind == 2) {
                int idx = s[i] - '0';
                if (count[idx] == k + 1)
                    kind--;
                count[idx]--;
                i++;
            }
            res += i;
            j++;
        }
        return n * (n + 1) / 2 - res;
    }
};