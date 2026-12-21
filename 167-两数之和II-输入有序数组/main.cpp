#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

// 力扣 167. 两数之和 II - 输入有序数组
// 思路提示（动手前先想清楚再写）：
//   numbers 已经「非递减有序」，要找到两个数之和等于 target，返回下标（从 1 开始）。
//   和第 1 题「两数之和」不同：那题无序，得用哈希表；这题有序，用「对撞指针」更省空间。
//   关键：left 指向最左（最小）、right 指向最右（最大）。
//     sum = numbers[left] + numbers[right]
//     - sum == target → 找到了；
//     - sum < target  → 和太小，需要更大的数，left++；
//     - sum > target  → 和太大，需要更小的数，right--。
//   题目保证有唯一解，所以循环里一定会命中 return。

void printVec(const vector<int>& nums) {
    cout << "[";
    for (size_t i = 0; i < nums.size(); i++) {
        cout << nums[i];
        if (i + 1 < nums.size()) cout << ", ";
    }
    cout << "]";
}

// TODO: 在这里手写你的实现，返回两个数的下标（从 1 开始）
vector<int> twoSum(vector<int>& numbers, int target) {
    // 提示：
    //   1. left = 0，right = numbers.size()-1。
    //   2. while (left < right)：
    //      - int sum = numbers[left] + numbers[right];
    //      - sum == target → return {left + 1, right + 1}（下标从 1 开始，别忘 +1）；
    //      - sum < target  → left++；
    //      - sum > target  → right--。
    //   3. 题目保证有解，不需要处理"没找到"的情况。
    int left = 0;
    int right = numbers.size() - 1;
    while (left < right) {
        int sum = numbers[left] + numbers[right];
        if (sum == target) {
            return {left + 1, right + 1};
        } else if (sum < target) {
            left++;
        } else {
            right--;
        }
    }
    return {};   // TODO: 替换成你的实现
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> input;
        int target;
        vector<int> expect;   // 期望的下标（1-based）
    };
    vector<TestCase> tests = {
        {{2, 7, 11, 15},        9,   {1, 2}},
        {{2, 3, 4},             6,   {1, 3}},
        {{-1, 0},              -1,   {1, 2}},
        {{1, 2, 3, 4, 4, 9},    8,   {4, 5}},
        {{5, 25, 75},         100,   {2, 3}},
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        vector<int> numbers = tests[i].input;   // 复制一份，避免改坏原始测试数据
        vector<int> result = twoSum(numbers, tests[i].target);
        bool ok = (result == tests[i].expect);

        cout << "测试 " << i + 1 << ": ";
        printVec(numbers);
        cout << " target=" << tests[i].target << " -> ";
        printVec(result);
        cout << "  (期望 ";
        printVec(tests[i].expect);
        cout << ")  " << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;
    return pass == (int)tests.size() ? 0 : 1;
}
