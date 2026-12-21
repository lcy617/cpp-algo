#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

// 力扣 88. 合并两个有序数组
// 思路提示（动手前先想清楚再写）：
//   nums1 有 m+n 个空间：前 m 个是有效元素，后面 n 个是 0 占位；nums2 有 n 个有效元素。
//   两个数组都「升序有序」，要把 nums2 合并进 nums1，结果仍升序，原地修改 nums1。
//   关键：正着从头填会覆盖 nums1 还没用到的元素，所以「从后往前」填：
//     i 指向 nums1 最后一个有效元素 (m-1)，j 指向 nums2 最后一个 (n-1)，
//     k 指向最终填充位置 (m+n-1)。
//   每次比较 nums1[i] 和 nums2[j]，谁大就把谁放到 nums1[k]，然后对应指针和 k 都往前移。
//   当 j < 0（nums2 全放完）就结束；nums1 剩下的元素本来就在正确位置，不用管。

void printVec(const vector<int>& nums) {
    cout << "[";
    for (size_t i = 0; i < nums.size(); i++) {
        cout << nums[i];
        if (i + 1 < nums.size()) cout << ", ";
    }
    cout << "]";
}

// TODO: 在这里手写你的实现，原地把 nums2 合并进 nums1
void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
    // 提示：
    //   1. 定义三个下标：i = m-1, j = n-1, k = m+n-1。
    //   2. 只要 j >= 0（nums2 还没放完）就循环：
    //      - 如果 i >= 0 且 nums1[i] > nums2[j]：nums1[k--] = nums1[i--]；
    //      - 否则：nums1[k--] = nums2[j--]。
    //   3. 循环结束后 nums1 就是合并结果（原地，无返回值）。
    int i = m - 1;
    int j = n - 1;
    int k = m + n - 1;
    while (j >= 0) {
        if (i >= 0 && nums1[i] > nums2[j]) {
            nums1[k--] = nums1[i--];
        } else {
            nums1[k--] = nums2[j--];
        }
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> nums1;
        int m;
        vector<int> nums2;
        int n;
        vector<int> expect;   // 合并后的 nums1
    };
    vector<TestCase> tests = {
        {{1, 2, 3, 0, 0, 0}, 3, {2, 5, 6}, 3, {1, 2, 2, 3, 5, 6}},
        {{1},                1, {},        0, {1}},
        {{0},                0, {1},       1, {1}},
        {{4, 5, 6, 0, 0, 0}, 3, {1, 2, 3}, 3, {1, 2, 3, 4, 5, 6}},
        {{2, 0},             1, {1},       1, {1, 2}},
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        vector<int> nums1 = tests[i].nums1;   // 复制一份，避免改坏原始测试数据
        merge(nums1, tests[i].m, tests[i].nums2, tests[i].n);
        bool ok = (nums1 == tests[i].expect);

        cout << "测试 " << i + 1 << ": ";
        printVec(nums1);
        cout << "  (期望 ";
        printVec(tests[i].expect);
        cout << ")  " << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;
    return pass == (int)tests.size() ? 0 : 1;
}
