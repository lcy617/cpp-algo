class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> count;
        for (int i = 0; i < nums.size(); i++) {
            auto it = count.find(target - nums[i]);
            if (it != count.end())
                return {it->second, i};
            count[nums[i]] = i;
        }
        return {};
    }
};