#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

// 力扣 26. 删除有序数组中的重复项
// 思路提示（动手前先想清楚再写）：
//   数组是「升序有序」的，所以重复元素一定紧挨在一起。
//   维护慢指针 slow，指向"下一个去重元素该写入的位置"。
//   注意：nums[0] 一定保留，所以 slow 从 1 开始。
//   快指针 fast 从 1 开始遍历：
//     - 如果 nums[fast] != nums[fast - 1]（出现了一个新值），就把它写到 nums[slow]，slow++；
//     - 否则（和前面重复）跳过。
//   最后返回 slow —— 它就是去重后的数组长度 k。
//   要求：原地修改，返回新长度；数组前 k 个元素是去重结果。

// 打印 nums 的前 k 个元素
void printFirst(const vector<int>& nums, int k) {
    cout << "[";
    for (int i = 0; i < k; i++) {
        cout << nums[i];
        if (i + 1 < k) cout << ", ";
    }
    cout << "]";
}

// TODO: 在这里手写你的实现，返回去重后的长度
int removeDuplicates(vector<int>& nums) {
    // 提示：
    //   1. 空数组直接 return 0。
    //   2. slow 表示"下一个去重元素该写入的位置"，从 1 开始（nums[0] 一定保留）。
    //   3. fast 从 1 开始遍历：只要 nums[fast] 和它前一个元素 nums[fast-1] 不同，
    //      就把它写到 nums[slow]，然后 slow++。
    //   4. 最后 return slow。
    if (nums.empty()) return 0;
    int slow = 1;
    for (int fast = 1; fast < nums.size(); fast++) {
        if (nums[fast] != nums[fast - 1]) {
            nums[slow++] = nums[fast];
        }
    }
    return slow;   
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> input;
        vector<int> expect;   // 期望的去重结果（它的长度就是 k）
    };
    vector<TestCase> tests = {
        {{1, 1, 2},                      {1, 2}},
        {{0, 0, 1, 1, 1, 2, 2, 3, 3, 4}, {0, 1, 2, 3, 4}},
        {{1, 2, 3},                      {1, 2, 3}},
        {{1, 1, 1},                      {1}},
        {{},                             {}},
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        vector<int> nums = tests[i].input;   // 复制一份，避免改坏原始测试数据
        int k = removeDuplicates(nums);

        // 检查返回的 k 是否等于期望长度，且前 k 个元素是否与期望一致
        bool ok = (k == (int)tests[i].expect.size());
        if (ok) {
            for (int j = 0; j < k; j++) {
                if (nums[j] != tests[i].expect[j]) { ok = false; break; }
            }
        }

        cout << "测试 " << i + 1 << ": k=" << k << " ";
        printFirst(nums, k);
        cout << "  (期望 ";
        printFirst(tests[i].expect, (int)tests[i].expect.size());
        cout << ")  " << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;
    return pass == (int)tests.size() ? 0 : 1;
}
