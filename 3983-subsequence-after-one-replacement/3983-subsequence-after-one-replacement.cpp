class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();

        if (n > m) return false;

        vector<int> left(n, -1), right(n, -1);

        int j = 0;

        for (int i = 0; i < n; i++) {
            while (j < m && s[i] != t[j]) {
                j++;
            }

            if (j < m) {
                left[i] = j;
                j++;
            } else {
                break;
            }
        }

        j = m - 1;

        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && s[i] != t[j]) {
                j--;
            }

            if (j >= 0) {
                right[i] = j;
                j--;
            } else {
                break;
            }
        }

        if (left[n - 1] != -1)
            return true;

        for (int i = 0; i < n; i++) {
            int l = (i == 0) ? -1 : left[i - 1];
            int r = (i == n - 1) ? m : right[i + 1];

            if (l != -1 || i == 0) {
                if (r != -1 && r != m && l < r - 1)
                    return true;
                if (i == n - 1 && l < m - 1)
                    return true;
            }
        }

        return false;
    }
};