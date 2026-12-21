#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

// 力扣 704. 二分查找
// 思路提示（动手前先想清楚再写）：
//   前提：数组已经升序有序。
//   每次取中间位置 mid，把 nums[mid] 和 target 比：
//     - 相等           -> 返回 mid
//     - nums[mid] < target -> 目标在右半边，left = mid + 1
//     - nums[mid] > target -> 目标在左半边，right = mid - 1
//   用「左闭右闭」：left = 0, right = nums.size() - 1，循环条件 left <= right。
//   mid 用 left + (right - left) / 2，避免 (left + right) 溢出。

int search(vector<int>& nums, int target) {
    // TODO：在这里写你的二分查找
    // 提示：
    //   int left = 0, right = (int)nums.size() - 1;
    //   while (left <= right) {
    //       int mid = left + (right - left) / 2;
    //       if (nums[mid] == target) return mid;
    //       else if (nums[mid] < target) left = mid + 1;
    //       else right = mid - 1;
    //   }
    //   return -1;
    int left = 0, right = (int)nums.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] == target) return mid;
        else if (nums[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> nums;
        int target;
        int expect;
    };
    vector<TestCase> tests = {
        {{-1, 0, 3, 5, 9, 12}, 9, 4},   // 在中间
        {{-1, 0, 3, 5, 9, 12}, 2, -1},  // 不存在
        {{5},                  5, 0},   // 只有一个元素，命中
        {{5},                  3, -1},  // 只有一个元素，未命中
        {{1, 2, 3, 4, 5},      1, 0},   // 在最左
        {{1, 2, 3, 4, 5},      5, 4},   // 在最右
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        int result = search(tests[i].nums, tests[i].target);
        bool ok = (result == tests[i].expect);
        cout << "测试 " << i + 1 << ": target=" << tests[i].target
             << " -> " << result << "  (期望 " << tests[i].expect << ")  "
             << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;
    return pass == (int)tests.size() ? 0 : 1;
}
