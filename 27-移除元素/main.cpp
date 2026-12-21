#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

// 力扣 27. 移除元素
// 思路提示（动手前先想清楚再写）：
//   给定数组 nums 和一个值 val，原地移除所有等于 val 的元素，返回新长度 k。
//   维护慢指针 slow，指向"下一个保留元素该写入的位置"（从 0 开始）。
//   注意：和第 26 题不同，这里没有"必须保留 nums[0]"的说法，所以 slow 从 0 开始。
//   快指针 fast 从左往右遍历：
//     - 如果 nums[fast] != val，就把它写到 nums[slow]，slow++；
//     - 如果 nums[fast] == val，跳过（就是要删掉的）。
//   最后返回 slow —— 它就是移除后数组的新长度 k。
//   要求：原地修改，只关心前 k 个元素（这里保留原相对顺序）。

// 打印 nums 的前 k 个元素
void printFirst(const vector<int>& nums, int k) {
    cout << "[";
    for (int i = 0; i < k; i++) {
        cout << nums[i];
        if (i + 1 < k) cout << ", ";
    }
    cout << "]";
}

// TODO: 在这里手写你的实现，返回移除 val 后的新长度
int removeElement(vector<int>& nums, int val) {
    // 提示：
    //   1. 慢指针 slow 从 0 开始（和 26 不同，这里没有"必须保留第一个"的说法）。
    //   2. 快指针 fast 从 0 遍历到 nums.size()：
    //      - nums[fast] != val：nums[slow++] = nums[fast]；
    //      - nums[fast] == val：跳过。
    //   3. 最后 return slow。
    int slow = 0;
    for (int fast = 0; fast < (int)nums.size(); fast++) {
        if (nums[fast] != val) {
            nums[slow++] = nums[fast];
        }
    }
    return slow;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> input;
        int val;
        vector<int> expect;   // 期望的前 k 个元素（它的长度就是 k）
    };
    vector<TestCase> tests = {
        {{3, 2, 2, 3},             3, {2, 2}},
        {{0, 1, 2, 2, 3, 0, 4, 2}, 2, {0, 1, 3, 0, 4}},
        {{1, 2, 3, 4},             5, {1, 2, 3, 4}},
        {{7, 7, 7},                7, {}},
        {{},                       0, {}},
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        vector<int> nums = tests[i].input;   // 复制一份，避免改坏原始测试数据
        int k = removeElement(nums, tests[i].val);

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
