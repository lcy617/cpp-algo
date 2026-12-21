#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

// 力扣 33. 搜索旋转排序数组
// 思路提示（动手前先想清楚再写）：
//   数组原本升序，在某点旋转了一下（值互不相同）。整体不再有序，不能直接和 target 比。
//   关键性质：从 mid 切开，至少有一半仍然是有序的。所以分两步：
//
//   1. 先判断哪一半有序：
//        if (nums[left] <= nums[mid])  -> 左半 [left, mid] 有序
//        else                          -> 右半 [mid, right] 有序
//   2. 再看 target 是否落在「有序的那一半」里：
//        - 左半有序时：若 nums[left] <= target < nums[mid] -> 去左半（right = mid - 1）
//                      否则去右半（left = mid + 1）
//        - 右半有序时：若 nums[mid] < target <= nums[right] -> 去右半（left = mid + 1）
//                      否则去左半（right = mid - 1）
//
//   易错点：判断左半有序要用 nums[left] <= nums[mid]（带等号），
//           否则当 left == mid（只剩两个元素）时会判断错。

int search(vector<int>& nums, int target) {
    // TODO：在这里写你的二分
    // 提示：
      int left = 0, right = (int)nums.size() - 1;
      while (left <= right) {
          int mid = left + (right - left) / 2;
          if (nums[mid] == target) return mid;
    
          if (nums[left] <= nums[mid]) {              // 左半有序
              if (nums[left] <= target && target < nums[mid])
                  right = mid - 1;                    // target 在左半
              else
                  left = mid + 1;                     // target 在右半
          } else {                                    // 右半有序
              if (nums[mid] < target && target <= nums[right])
                  left = mid + 1;                     // target 在右半
              else
                  right = mid - 1;                    // target 在左半
          }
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
        {{4, 5, 6, 7, 0, 1, 2}, 0, 4},  // 标准示例
        {{4, 5, 6, 7, 0, 1, 2}, 3, -1}, // 不存在
        {{1},                  0, -1},  // 单元素，未命中
        {{1},                  1, 0},   // 单元素，命中
        {{3, 1},               1, 1},   // 两元素，旋转过，target 在右
        {{1, 3},               3, 1},   // 两元素，未旋转，target 在右
        {{5, 1, 3},            5, 0},   // 三元素，target 在左
        {{5, 1, 2, 3, 4},      1, 1},   // target 在无序的一侧，仍能找到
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
