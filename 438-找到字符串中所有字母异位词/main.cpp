#include <iostream>
#include <windows.h>
#include <string>
#include <vector>
using namespace std;

// 力扣 438. 找到字符串中所有字母异位词
// 思路提示（动手前先想清楚再写）：
//   「字母异位词」= 由相同字母、相同次数组成、只是顺序可能不同的字符串。
//   所以「s 的某个子串是不是 p 的异位词」可以翻译成：这个子串里每个字母的出现次数，是否和 p 一模一样。
//   这就是「定长滑动窗口」：窗口长度固定 = p 的长度，每右移一格就「吐掉一个旧字符、吃进一个新字符」。
//   关键：用一个长度 26 的数组当计数器（下标 0~25 对应 'a'~'z'），比较两个数组是否相等即可。
//   和 3 题的区别：3 题是「变长窗口 + 记录字符位置」，这题是「定长窗口 + 记录字符次数」。

vector<int> findAnagrams(string s, string p) {
    // 提示：
    //   1. 先特判：s 比 p 还短，不可能有异位词，直接返回空。
    //   2. vector<int> pcnt(26, 0), wcnt(26, 0);
    //      遍历 p：pcnt[c - 'a']++;          // 统计 p 里每个字母出现几次
    //   3. 初始化第一个窗口：把 s[0..m-1] 这 m 个字符填进 wcnt。
    //   4. 若 wcnt == pcnt，说明窗口 [0, m-1] 是异位词，记下起点 0。
    //   5. 窗口整体右移：for (int i = m; i < n; i++) {
    //        wcnt[s[i] - 'a']++;             // 吃进新字符
    //        wcnt[s[i - m] - 'a']--;         // 吐出最左边旧字符
    //        if (wcnt == pcnt) ans.push_back(i - m + 1);
    //      }
    //   6. return ans;
    vector<int> ans;
    int n = (int)s.size(), m = (int)p.size();
    if (n < m) return ans;

    vector<int> pcnt(26, 0), wcnt(26, 0);
    for (char c : p) pcnt[c - 'a']++;

    // 初始化第一个窗口
    for (int i = 0; i < m; i++) wcnt[s[i] - 'a']++;

    if (wcnt == pcnt) ans.push_back(0);

    // 窗口整体右移一格：吃进 s[i]，吐出 s[i - m]
    for (int i = m; i < n; i++) {
        wcnt[s[i] - 'a']++;
        wcnt[s[i - m] - 'a']--;
        if (wcnt == pcnt) ans.push_back(i - m + 1);
    }
    return ans;
}

void printVec(const vector<int>& v) {
    cout << "[";
    for (size_t i = 0; i < v.size(); i++) {
        cout << v[i];
        if (i + 1 < v.size()) cout << ", ";
    }
    cout << "]";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        string s;
        string p;
        vector<int> expect;   // 期望的起始下标集合
    };
    vector<TestCase> tests = {
        {"cbaebabacd", "abc", {0, 6}},            // "cba" 和 "bac"
        {"abab",       "ab",  {0, 1, 2}},         // 每个长度 2 的窗口都是异位词
        {"baa",        "aa",  {1}},               // 只有 "aa"
        {"a",          "a",   {0}},               // 只有一个字符
        {"af",         "be",  {}},                // 无匹配，返回空
        {"aaaaaaaaaa", "aaaaaaaaaaaaa", {}},      // p 比 s 长，返回空
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        vector<int> result = findAnagrams(tests[i].s, tests[i].p);
        bool ok = (result == tests[i].expect);
        cout << "测试 " << i + 1 << ": s=\"" << tests[i].s << "\", p=\"" << tests[i].p << "\" -> ";
        printVec(result);
        cout << "  (期望 ";
        printVec(tests[i].expect);
        cout << ")  " << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;
    return pass == (int)tests.size() ? 0 : 1;
}
