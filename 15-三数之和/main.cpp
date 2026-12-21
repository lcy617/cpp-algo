#include <iostream>
#include <windows.h>
#include <vector>
#include <algorithm>
using namespace std;

// 力扣 15. 三数之和
// 思路提示（动手前先想清楚再写）：
//   和第 167 题「两数之和 II」是同一套对撞指针，但多了一层外循环 + 去重。
//   核心：先排序 → 固定第一个数 i，剩下区间 [i+1, n-1] 用 left/right 对撞找「和为 -nums[i]」的两个数。
//   最难的是「去重」：答案里不能有重复的三元组，i、left、right 三处都要跳过相同的值。

void printVec(const vector<int>& nums) {
    cout << "[";
    for (size_t i = 0; i < nums.size(); i++) {
        cout << nums[i];
        if (i + 1 < nums.size()) cout << ", ";
    }
    cout << "]";
}

void printResult(const vector<vector<int>>& res) {
    cout << "[";
    for (size_t i = 0; i < res.size(); i++) {
        printVec(res[i]);
        if (i + 1 < res.size()) cout << ", ";
    }
    cout << "]";
}

// 把答案标准化：每个三元组内部排序 + 三元组之间排序，方便和期望值比较
vector<vector<int>> normalize(vector<vector<int>> res) {
    for (auto& t : res) sort(t.begin(), t.end());
    sort(res.begin(), res.end());
    return res;
}

// TODO: 在这里手写你的实现，返回所有「和为 0 且不重复」的三元组
vector<vector<int>> threeSum(vector<int>& nums) {
    // 提示：
    //   1. sort(nums.begin(), nums.end());   // 先排序，对撞指针的前提
    //   2. for (int i = 0; i < n; i++) 固定第一个数：
    //      - 去重：if (i > 0 && nums[i] == nums[i-1]) continue;   // 跳过重复的 i
    //      - int left = i + 1, right = n - 1;
    //      - while (left < right)：
    //          int sum = nums[i] + nums[left] + nums[right];
    //          - sum == 0 → 记下 {nums[i], nums[left], nums[right]}，
    //                       然后 left++、right--，并各自跳过重复值（去重）；
    //          - sum < 0  → left++（和太小，要更大的数）；
    //          - sum > 0  → right--（和太大，要更小的数）。
    //   3. 返回结果。
    sort(nums.begin(), nums.end());
    vector<vector<int>> result;
    for (int i = 0; i < nums.size(); i++) {
        if (i > 0 && nums[i] == nums[i-1]) continue;
        int left = i + 1;
        int right = nums.size() - 1;
        while (left < right) {
            int sum = nums[i] + nums[left] + nums[right];
            if (sum == 0) {
                result.push_back({nums[i], nums[left], nums[right]});
                left++;
                right--;
                while (left < right && nums[left] == nums[left-1]) left++;
                while (left < right && nums[right] == nums[right+1]) right--;
            } else if (sum < 0) {
                left++;
            } else {
                right--;
            }
        }
    }
    return result;      
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> input;
        vector<vector<int>> expect;   // 期望的三元组集合（已按顺序排好）
    };
    vector<TestCase> tests = {
        {{-1, 0, 1, 2, -1, -4},  {{-1, -1, 2}, {-1, 0, 1}}},
        {{0, 1, 1},              {}},
        {{0, 0, 0},              {{0, 0, 0}}},
        {{0, 0, 0, 0},           {{0, 0, 0}}},       // 有重复 0，但答案仍只有一组
        {{-2, 0, 1, 1, 2},       {{-2, 0, 2}, {-2, 1, 1}}},
        {{-1, -1, 0, 1},         {{-1, 0, 1}}},      // 有两个 -1，去重后只剩一组
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        vector<int> nums = tests[i].input;   // 复制一份，避免改坏原始测试数据
        vector<vector<int>> result = threeSum(nums);
        bool ok = (normalize(result) == normalize(tests[i].expect));

        cout << "测试 " << i + 1 << ": ";
        printVec(nums);
        cout << " -> ";
        printResult(result);
        cout << "  (期望 ";
        printResult(tests[i].expect);
        cout << ")  " << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;
    return pass == (int)tests.size() ? 0 : 1;
}
