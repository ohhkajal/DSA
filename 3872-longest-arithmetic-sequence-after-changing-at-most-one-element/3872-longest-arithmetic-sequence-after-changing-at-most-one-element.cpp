class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> L(n, 2), R(n, 2);

        L[0] = 1;
        R[n - 1] = 1;

        for (int i = 1; i < n; i++) {
            if (i >= 2 && nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                L[i] = L[i - 1] + 1;
            }
        }

        for (int i = n - 2; i >= 0; i--) {
            if (i + 2 < n && nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                R[i] = R[i + 1] + 1;
            }
        }

        int ans = 3;

        for (int i = 0; i < n; i++) {
            ans = max(ans, L[i]);
            ans = max(ans, R[i]);

            if (i > 0) {
                ans = max(ans, L[i - 1] + 1);
            }

            if (i + 1 < n) {
                ans = max(ans, R[i + 1] + 1);
            }

            if (i > 0 && i < n - 1) {
                long long diff = (long long)nums[i + 1] - nums[i - 1];

                if (diff % 2 == 0) {
                    diff /= 2;

                    int left = 1, right = 1;

                    if (i > 1 && nums[i - 1] - nums[i - 2] == diff) {
                        left = L[i - 1];
                    }

                    if (i + 2 < n && nums[i + 2] - nums[i + 1] == diff) {
                        right = R[i + 1];
                    }

                    ans = max(ans, left + 1 + right);
                }
            }
        }

        return ans;
    }
};