#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

// 力扣 367. 有效的完全平方数
// 思路提示（动手前先想清楚再写）：
//   判断 num 是不是完全平方数，即是否存在整数 r 使 r*r == num。
//   和 69 的区别：69 是「找边界」（最大 r 使 r*r <= x），367 是「找精确匹配」，
//   更接近 704 的模板：
//     - mid*mid == num  -> return true
//     - mid*mid <  num  -> 往右找：left = mid + 1
//     - mid*mid >  num  -> 往左找：right = mid - 1
//   循环结束还没命中就 return false。
//   易错点：mid*mid 会溢出 int，转 (long long)。

bool isPerfectSquare(int num) {
    // TODO：在这里写你的二分
    // 提示：
    //   int left = 0, right = num;
    //   while (left <= right) {
    //       int mid = left + (right - left) / 2;
    //       long long sq = (long long)mid * mid;   // 防溢出
    //       if (sq == num) return true;
    //       else if (sq < num) left = mid + 1;
    //       else right = mid - 1;
    //   }
    //   return false;
    int left = 0, right = num;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        long long sq = (long long)mid * mid;
        if (sq == num) return true;
        else if (sq < num) left = mid + 1;
        else right = mid - 1;
    }
    return false;                               
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        int num;
        bool expect;
    };
    vector<TestCase> tests = {
        {16,         true},   // 4²
        {14,         false},  // 非完全平方数
        {1,          true},   // 1²
        {2,          false},  // 比 1 大、比 4 小
        {0,          true},   // 0²=0（边界）
        {2147395600, true},   // 46340²，边界命中
        {2147483647, false},  // int 上限，非完全平方数
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        bool result = isPerfectSquare(tests[i].num);
        bool ok = (result == tests[i].expect);
        cout << "测试 " << i + 1 << ": num=" << tests[i].num
             << " -> " << (result ? "true" : "false")
             << "  (期望 " << (tests[i].expect ? "true" : "false") << ")  "
             << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;
    return pass == (int)tests.size() ? 0 : 1;
}
