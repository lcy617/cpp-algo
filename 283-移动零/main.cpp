#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

// 力扣 283. 移动零
// 思路提示（动手前先想清楚再写）：
//   维护一个「慢指针 slow」，它始终指向"下一个非零元素该放的位置"（从 0 开始）。
//   再用「快指针 fast」从左往右遍历整个数组：
//     - 遇到非零元素，就把它交换到 slow 的位置（swap），然后 slow 前进一格；
//     - 遇到 0 就跳过不管。
//   这样非零元素会按原顺序被"挤"到前面，所有 0 自然被交换到末尾。
//   要求：原地修改（in-place），不能额外开一个新数组。

void printVec(const vector<int>& nums) {
    cout << "[";
    for (size_t i = 0; i < nums.size(); i++) {
        cout << nums[i];
        if (i + 1 < nums.size()) cout << ", ";
    }
    cout << "]";
}

// TODO: 在这里手写你的实现
void moveZeroes(vector<int>& nums) {
    // 提示：
    //   1. 定义慢指针 slow，初值 0。
    //   2. 用 for 循环让快指针 fast 从 0 走到 nums.size()。
    //   3. 如果 nums[fast] != 0：swap(nums[slow], nums[fast])，然后 slow++。
    //   4. （原地修改，用 std::swap；不需要返回值）
    int slow = 0;
    for (int fast = 0; fast < nums.size(); fast++) {
        if (nums[fast] != 0) {
            swap(nums[slow], nums[fast]);
            slow++;
        }
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> input;
        vector<int> expect;
    };
    vector<TestCase> tests = {
        {{0, 1, 0, 3, 12}, {1, 3, 12, 0, 0}},
        {{0},               {0}},
        {{1, 0},            {1, 0}},
        {{1, 2, 3, 4},      {1, 2, 3, 4}},
        {{0, 0, 1},         {1, 0, 0}},
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        vector<int> nums = tests[i].input;   // 复制一份，避免改坏原始测试数据
        moveZeroes(nums);
        bool ok = (nums == tests[i].expect);

        cout << "测试 " << i + 1 << ": ";
        printVec(nums);
        cout << "  (期望 ";
        printVec(tests[i].expect);
        cout << ")  " << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;
    return pass == (int)tests.size() ? 0 : 1;
}
