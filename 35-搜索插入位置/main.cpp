#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

// 力扣 35. 搜索插入位置
// 思路提示（动手前先想清楚再写）：
//   这题和 704 几乎一样，唯一区别：找不到时返回「插入位置」，不是 -1。
//   关键：二分循环结束时，left 正好停在「第一个 > target 的位置」，这就是插入位置。
//   所以只需要把 704 的闭区间模板照抄过来，把最后的 `return -1` 改成 `return left`。
//   （如果 target 存在，会提前 `return mid`，走不到最后那行。）

int searchInsert(vector<int>& nums, int target) {
    // TODO：仿照 704 的闭区间模板写，最后 return left（而不是 return -1）
    // 提示：
    //   int left = 0, right = (int)nums.size() - 1;
    //   while (left <= right) {
    //       int mid = left + (right - left) / 2;
    //       if (nums[mid] == target) return mid;
    //       else if (nums[mid] < target) left = mid + 1;
    //       else right = mid - 1;
    //   }
    //   return left;   // ← 唯一改动
    return 0;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> nums;
        int target;
        int expect;
    };
    vector<TestCase> tests = {
        {{1, 3, 5, 6}, 5, 2},   // 存在，返回下标
        {{1, 3, 5, 6}, 2, 1},   // 不存在，插到 1 和 3 之间
        {{1, 3, 5, 6}, 7, 4},   // 比所有元素都大，插到末尾
        {{1, 3, 5, 6}, 0, 0},   // 比所有元素都小，插到开头
        {{1},          1, 0},   // 单元素，命中
        {{1},          0, 0},   // 单元素，target 更小
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        int result = searchInsert(tests[i].nums, tests[i].target);
        bool ok = (result == tests[i].expect);
        cout << "测试 " << i + 1 << ": target=" << tests[i].target
             << " -> " << result << "  (期望 " << tests[i].expect << ")  "
             << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;
    return pass == (int)tests.size() ? 0 : 1;
}
