#include <iostream>
#include <windows.h>
#include <vector>
#include <climits>   // 提供 INT_MAX
using namespace std;

// 力扣 209. 长度最小的子数组
// 思路提示（动手前先想清楚再写）：
//   这是「滑动窗口」的模板题：用 left、right 两个指针维护一个连续子数组（窗口）。
//   right 一路往右扩展，把元素加进窗口；当窗口内元素之和 >= target 时，
//   就尝试收缩 left（题目要「最短」，窗口越小越好），同时记录当前最小长度。
//   关键技巧：sum 不用每次重新累加，right 右移就 sum += nums[right]，left 右移就 sum -= nums[left]。

void printVec(const vector<int>& nums) {
    cout << "[";
    for (size_t i = 0; i < nums.size(); i++) {
        cout << nums[i];
        if (i + 1 < nums.size()) cout << ", ";
    }
    cout << "]";
}

// TODO: 在这里手写你的实现，返回满足「和 >= target」的最短连续子数组长度
int minSubArrayLen(int target, vector<int>& nums) {
    // 提示：
    //   1. int left = 0, sum = 0, ans = INT_MAX;   // ans 先设成"无穷大"，方便取最小值
    //   2. for (int right = 0; right < nums.size(); right++) {
    //        sum += nums[right];                    // 窗口向右扩张，纳入新元素
    //        while (sum >= target) {                // 窗口和已经达标，尝试收缩让它变短
    //            ans = min(ans, right - left + 1);  // 记录当前窗口长度
    //            sum -= nums[left];                 // 把最左边的元素移出窗口
    //            left++;                             // 左边界右移
    //        }
    //      }
    //   3. return ans == INT_MAX ? 0 : ans;         // ans 没被更新过，说明不存在，返回 0
    int left = 0, sum = 0, ans = INT_MAX;
    for (int right = 0; right < nums.size(); right++) {
        sum += nums[right];
        while (sum >= target) {
            ans = min(ans, right - left + 1);
            sum -= nums[left];
            left++;
        }
    }
    return ans == INT_MAX ? 0 : ans;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        int target;
        vector<int> input;
        int expect;   // 期望的最短长度
    };
    vector<TestCase> tests = {
        {7,   {2, 3, 1, 2, 4, 3},       2},   // [4,3] 长度 2
        {4,   {1, 4, 4},                1},   // [4] 长度 1
        {11,  {1, 1, 1, 1, 1, 1, 1, 1}, 0},   // 全加起来才 8 < 11，不存在
        {15,  {1, 2, 3, 4, 5},          5},   // 只能取整个数组
        {6,   {1, 2, 3},                3},   // [1,2,3] 长度 3
        {100, {1, 2, 3},                0},   // 不存在
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        vector<int> nums = tests[i].input;   // 复制一份，避免改坏原始测试数据
        int result = minSubArrayLen(tests[i].target, nums);
        bool ok = (result == tests[i].expect);

        cout << "测试 " << i + 1 << ": target=" << tests[i].target << " ";
        printVec(nums);
        cout << " -> " << result << "  (期望 " << tests[i].expect << ")  "
             << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;
    return pass == (int)tests.size() ? 0 : 1;
}
