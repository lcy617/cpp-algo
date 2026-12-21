#include <iostream>
#include <windows.h>
#include <string>
#include <vector>
using namespace std;

// 力扣 567. 字符串的排列
// 思路提示（动手前先想清楚再写）：
//   这题和 438 几乎一模一样，还是「定长滑动窗口 + 字母计数」。
//   区别只有两点：
//     1. 438 要找「所有」异位词的起点（返回 vector），这题只问「是否存在」（返回 bool）；
//     2. 一旦找到第一个匹配，就可以直接 return true 提前收工，不用跑完全程。
//   翻译成大白话：s2 里有没有一个长度等于 s1、且字母组成和 s1 完全相同的连续子串？

bool checkInclusion(string s1, string s2) {
    // 提示（和 438 的 findAnagrams 同一个骨架）：
    //   1. 特判：s1 比 s2 长，直接 false。
    //   2. vector<int> pcnt(26, 0), wcnt(26, 0);
    //      for (char c : s1) pcnt[c - 'a']++;      // s1 的字母计数
    //   3. 初始化第一个窗口：for (int i = 0; i < m; i++) wcnt[s2[i] - 'a']++;
    //   4. if (wcnt == pcnt) return true;           // 第一个窗口就命中
    //   5. 窗口右移：for (int i = m; i < n; i++) {
    //        wcnt[s2[i] - 'a']++;                  // 吃进新字符
    //        wcnt[s2[i - m] - 'a']--;              // 吐出旧字符
    //        if (wcnt == pcnt) return true;        // 命中，提前返回
    //      }
    //   6. return false;                            // 跑完都没命中
    int m = (int)s1.size(), n = (int)s2.size();
    if (m > n) return false;

    vector<int> pcnt(26, 0), wcnt(26, 0);
    for (char c : s1) pcnt[c - 'a']++;

    // 初始化第一个窗口
    for (int i = 0; i < m; i++) wcnt[s2[i] - 'a']++;

    if (wcnt == pcnt) return true;

    // 窗口整体右移一格：吃进 s2[i]，吐出 s2[i - m]
    for (int i = m; i < n; i++) {
        wcnt[s2[i] - 'a']++;
        wcnt[s2[i - m] - 'a']--;
        if (wcnt == pcnt) return true;
    }
    return false;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        string s1;
        string s2;
        bool expect;
    };
    vector<TestCase> tests = {
        {"ab",   "eidbaooo", true},   // 子串 "ba"
        {"ab",   "eidboaoo", false},  // 没有 ab 的排列
        {"a",    "a",        true},   // 单字符
        {"adc",  "dcda",     true},   // "cda" 是 adc 的排列（顺序可乱）
        {"abc",  "bbbca",    true},   // "bca" 命中，注意 b 重复不算冲突
        {"abcd", "abc",      false},  // s1 比 s2 长
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        bool result = checkInclusion(tests[i].s1, tests[i].s2);
        bool ok = (result == tests[i].expect);
        cout << "测试 " << i + 1 << ": s1=\"" << tests[i].s1 << "\", s2=\"" << tests[i].s2 << "\" -> "
             << (result ? "true" : "false") << "  (期望 " << (tests[i].expect ? "true" : "false") << ")  "
             << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;
    return pass == (int)tests.size() ? 0 : 1;
}
