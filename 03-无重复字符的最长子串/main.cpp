#include <iostream>
#include <windows.h>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>   // 提供 max
using namespace std;

// 力扣 3. 无重复字符的最长子串
// 思路提示（动手前先想清楚再写）：
//   还是「滑动窗口」，和 209 是一家人：用 left、right 维护一个「没有重复字符」的子串窗口。
//   right 一路向右扩展；一旦新字符让窗口里出现重复，就移动 left 把重复字符挤出去。
//   和 209 的区别：209 用「累加和」判断窗口是否达标，这题用「哈希表」记录每个字符
//   最近一次出现的位置，用来判断当前字符是否已经在窗口里、以及 left 该往哪跳。
//   最关键的坑：left 只能往右跳、不能回退——所以只有当「重复字符的旧位置 >= left」才算真重复。

int lengthOfLongestSubstring(string s) {
    // 提示（先用 unordered_map 写，熟练后可换成 vector<int> last(128, -1) 更快）：
    //   1. unordered_map<char, int> last;   // 键：字符，值：它最近一次出现的下标
    //   2. int left = 0, ans = 0;
    //   3. for (int right = 0; right < (int)s.size(); right++) {
    //        char c = s[right];
    //        // 若 c 出现过、且上次出现位置 >= left，说明 c 已经在窗口内重复了
    //        if (last.count(c) && last[c] >= left) {
    //            left = last[c] + 1;            // left 跳到重复字符的下一位
    //        }
    //        last[c] = right;                   // 更新 c 最近一次出现的位置
    //        ans = max(ans, right - left + 1);  // 更新当前窗口长度
    //      }
    //   4. return ans;
    unordered_map<char, int> last;
    int left = 0, ans = 0;
    for (int right = 0; right < (int)s.size(); right++) {
        char c = s[right];
        if (last.count(c) && last[c] >= left) {
            left = last[c] + 1;
        }
        last[c] = right;
        ans = max(ans, right - left + 1);
    }
    return ans;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        string input;
        int expect;   // 期望的最长子串长度
    };
    vector<TestCase> tests = {
        {"abcabcbb", 3},   // 最长 "abc"
        {"bbbbb",    1},   // 最长 "b"
        {"pwwkew",   3},   // 最长 "wke" / "kew"
        {"",         0},   // 空串
        {" ",        1},   // 单个空格也算一个字符
        {"au",       2},   // 无重复，整串
        {"dvdf",     3},   // 注意：不能在「第一次重复」时直接清空重来，答案是 "vdf"
        {"aab",      2},   // "ab"
        {"abba",     2},   // left 只能往右跳，别被旧位置拉回去
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        int result = lengthOfLongestSubstring(tests[i].input);
        bool ok = (result == tests[i].expect);
        cout << "测试 " << i + 1 << ": \"" << tests[i].input << "\" -> "
             << result << "  (期望 " << tests[i].expect << ")  "
             << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;
    return pass == (int)tests.size() ? 0 : 1;
}
