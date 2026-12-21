#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

// 力扣 69. x 的平方根
// 思路提示（动手前先想清楚再写）：
//   目标：找最大的整数 r，满足 r * r <= x。
//   关键观察：「mid*mid <= x」这个判断是单调的——前半段都满足，后半段都不满足，
//   所以能用二分找「分界点」，本质上就是 34 题「找右边界」的套路：
//     - mid*mid <= x  -> 记下 ans = mid，继续往右找更大的：left = mid + 1
//     - mid*mid >  x  -> 太大了，往左找：right = mid - 1
//   易错点：mid*mid 会溢出 int，要转成 (long long)mid * mid，或用 mid <= x / mid 判断。

int mySqrt(int x) {
    // TODO：在这里写你的二分
    // 提示：
    //   int left = 0, right = x;
    //   int ans = 0;                 // 记录「当前找到的最大满足 mid*mid <= x 的数」
    //   while (left <= right) {
    //       int mid = left + (right - left) / 2;
    //       if ((long long)mid * mid <= x) {   // 注意：转 long long 防溢出
    //           ans = mid;                     // 命中：记下，继续往右找
    //           left = mid + 1;
    //       } else {
    //           right = mid - 1;
    //       }
    //   }
    //   return ans;

    int left = 0, right = x;
    int ans = 0;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if ((long long)mid * mid <= x) {
            ans = mid;
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }
    return ans; // 返回的是满足条件的最大整数
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        int x;
        int expect;
    };
    vector<TestCase> tests = {
        {4,          2},   // 完全平方数
        {8,          2},   // 非完全平方数，取整
        {0,          0},   // 0 的平方根是 0
        {1,          1},   // 1 的平方根是 1
        {2,          1},   // 比 1 大、比 4 小
        {15,         3},   // 3²=9, 4²=16，取 3
        {16,         4},   // 边界：正好 4²
        {2147483647, 46340}, // 经典：int 上限，验证 mid*mid 溢出处理（46340²=2147395600）
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        int result = mySqrt(tests[i].x);
        bool ok = (result == tests[i].expect);
        cout << "测试 " << i + 1 << ": x=" << tests[i].x
             << " -> " << result << "  (期望 " << tests[i].expect << ")  "
             << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;
    return pass == (int)tests.size() ? 0 : 1;
}
