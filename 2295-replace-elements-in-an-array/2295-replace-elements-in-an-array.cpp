class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> pos;

        for (int i = 0; i < nums.size(); i++) {
            pos[nums[i]] = i;
        }

        for (auto& op : operations) {
            int from = op[0];
            int to = op[1];

            int idx = pos[from];

            nums[idx] = to;

            pos[to] = idx;
            pos.erase(from);
        }

        return nums;
    }
};