#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

// 力扣 34. 在排序数组中查找元素的第一个和最后一个位置
// 思路提示（动手前先想清楚再写）：
//   还是二分查找，只是这次要找「两个位置」：第一个 target 和最后一个 target。
//   方法：做两次二分，分别找左边界和右边界，本质上还是 704 的闭区间模板。
//
//   【找左边界】第一个 == target 的位置：
//     - 当 nums[mid] == target 时，先记下 mid，但不要停——继续往左找（right = mid - 1）。
//     - 循环结束时，start 就是最靠左的那个（找不到就保持 -1）。
//
//   【找右边界】最后一个 == target 的位置：
//     - 当 nums[mid] == target 时，先记下 mid，继续往右找（left = mid + 1）。
//     - 循环结束时，end 就是最靠右的那个。
//
//   一句话：把 704 的「命中就 return」改成「命中就记下、继续缩区间」。

vector<int> searchRange(vector<int>& nums, int target) {
    // TODO：写两次二分，分别找左边界和右边界
    // 提示：
    //   1. 先找左边界：
    //        int left = 0, right = (int)nums.size() - 1;
    //        int start = -1;
    //        while (left <= right) {
    //            int mid = left + (right - left) / 2;
    //            if (nums[mid] == target) { start = mid; right = mid - 1; }  // 记下，继续往左找
    //            else if (nums[mid] < target) left = mid + 1;
    //            else right = mid - 1;
    //        }
    //   2. 再找右边界（和上面几乎一样，命中时改成 left = mid + 1 继续往右找）
    //   3. return {start, end};
    int left = 0, right = (int)nums.size() - 1;
    int start = -1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] == target) { start = mid; right = mid - 1; }
        else if (nums[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    left = 0, right = (int)nums.size() - 1;
    int end = -1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] == target) { end = mid; left = mid + 1; }
        else if (nums[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return {start, end};
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> nums;
        int target;
        vector<int> expect;
    };
    vector<TestCase> tests = {
        {{5, 7, 7, 8, 8, 10}, 8, {3, 4}},    // 标准：多个 8
        {{5, 7, 7, 8, 8, 10}, 6, {-1, -1}},  // 不存在
        {{},                    0, {-1, -1}}, // 空数组
        {{1},                   1, {0, 0}},   // 单元素命中
        {{1},                   2, {-1, -1}}, // 单元素未命中
        {{2, 2},                2, {0, 1}},   // 全部是 target（2 个）
        {{2, 2, 2},             2, {0, 2}},   // 全部是 target（3 个）
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        vector<int> result = searchRange(tests[i].nums, tests[i].target);
        bool ok = (result == tests[i].expect);
        cout << "测试 " << i + 1 << ": target=" << tests[i].target
             << " -> [" << result[0] << ", " << result[1] << "]"
             << "  (期望 [" << tests[i].expect[0] << ", " << tests[i].expect[1] << "])  "
             << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;
    return pass == (int)tests.size() ? 0 : 1;
}
