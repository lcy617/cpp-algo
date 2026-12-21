#include <iostream>
#include <windows.h>
#include <vector>
#include <cstdlib>   // abs
using namespace std;

// 力扣 977. 有序数组的平方
// 思路提示（动手前先想清楚再写）：
//   nums 是「非递减有序」的，但可能有负数，比如 [-4, -1, 0, 3, 10]。
//   平方后负数和正数都会变大，顺序会被打乱。
//   关键观察：平方后的「最大值」一定出现在原数组的两端——
//     最左边是最小的负数（平方很大），最右边是最大的正数（平方也很大）。
//   所以用「对撞指针」：left 指向最左、right 指向最右，
//     比较两端谁的「绝对值」更大，把更大的那个平方放到结果数组的「末尾」，
//     然后移动对应指针。结果数组从后往前填，天然有序，不用再排序。
//   要求：返回一个新数组（非原地修改），大小为 n。

void printVec(const vector<int>& nums) {
    cout << "[";
    for (size_t i = 0; i < nums.size(); i++) {
        cout << nums[i];
        if (i + 1 < nums.size()) cout << ", ";
    }
    cout << "]";
}

// TODO: 在这里手写你的实现，返回平方后仍有序的数组
vector<int> sortedSquares(vector<int>& nums) {
    // 提示：
    //   1. 定义结果数组 result，大小和 nums 相同。
    //   2. 左右指针 left = 0、right = nums.size()-1；pos = nums.size()-1 从末尾往前填。
    //   3. 每次比较 abs(nums[left]) 和 abs(nums[right])（或直接比较两者平方）：
    //      - 左端绝对值更大 → 把 nums[left]^2 放进 result[pos]，left++；
    //      - 否则            → 把 nums[right]^2 放进 result[pos]，right--。
    //      无论哪种情况，pos 都要前移（pos--）。
    //   4. 循环条件 left <= right（相等时还要处理那一个元素），最后返回 result。
    vector<int> result(nums.size());
    int left = 0;
    int right = nums.size() - 1;
    int pos = nums.size() - 1;
    while (left <= right) {
        if (abs(nums[left]) > abs(nums[right])) {
            result[pos] = nums[left] * nums[left];
            left++;
        } else {
            result[pos] = nums[right] * nums[right];
            right--;
        }
        pos--;
    }
    return result;   // TODO: 替换成你的实现
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> input;
        vector<int> expect;   // 平方后排序的结果
    };
    vector<TestCase> tests = {
        {{-4, -1, 0, 3, 10}, {0, 1, 9, 16, 100}},
        {{-7, -3, 2, 3, 11}, {4, 9, 9, 49, 121}},
        {{-5, -3, -2, -1},   {1, 4, 9, 25}},
        {{0, 1, 2, 3},       {0, 1, 4, 9}},
        {{-1},               {1}},
        {{0},                {0}},
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        vector<int> nums = tests[i].input;   // 复制一份，避免改坏原始测试数据
        vector<int> result = sortedSquares(nums);
        bool ok = (result == tests[i].expect);

        cout << "测试 " << i + 1 << ": ";
        printVec(nums);
        cout << " -> ";
        printVec(result);
        cout << "  (期望 ";
        printVec(tests[i].expect);
        cout << ")  " << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;
    return pass == (int)tests.size() ? 0 : 1;
}
