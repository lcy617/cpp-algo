#include <iostream>
#include <windows.h>
#include <string>
#include <vector>
#include <climits>   // 提供 INT_MAX
using namespace std;

// 力扣 76. 最小覆盖子串
// 思路提示（动手前先想清楚再写）：
//   这是滑动窗口的 Hard 综合题：它把「变长窗口」（209、3）和「字母计数」（438、567）串起来了。
//   目标：在 s 里找一段「最短」的连续子串，让它包含 t 里所有字符（含重复次数）。
//   套路还是老一套：right 一路向右扩张，直到窗口「覆盖」了 t；然后 left 向右收缩，把窗口压到最短。
//   难点只在：怎么高效判断「窗口是否已经覆盖 t」。
//   技巧：用一个 valid 计数器记录「已经满足需求的字符种类数」，避免每次都把整个计数数组扫一遍。

string minWindow(string s, string t) {
    // 提示：
    //   1. vector<int> need(128, 0);  for (char c : t) need[c]++;
    //      注意：这题有大写也有小写，所以数组开 128，直接用字符本身当索引（char 本质是整数）。
    //   2. int needCnt = 0;   // t 里「不同字符」的种数（即 need[c] > 0 的个数）
    //   3. 滑动：left=0, valid=0, start=0, len=INT_MAX
    //      for (right 从 0 到 n-1) {
    //        c = s[right];  window[c]++;          // 右边界扩张
    //        if (need[c] > 0 && window[c] == need[c]) valid++;   // 这个字符刚好满足
    //        while (valid == needCnt) {           // 窗口已覆盖 t，尝试收缩
    //          if (right - left + 1 < len) { len = ...; start = left; }  // 更新答案
    //          d = s[left];
    //          if (need[d] > 0 && window[d] == need[d]) valid--;  // 移出的字符会破坏满足
    //          window[d]--;  left++;              // 左边界收缩
    //        }
    //      }
    //   4. return len == INT_MAX ? "" : s.substr(start, len);
    int n = (int)s.size();
    vector<int> need(128, 0);
    for (char c : t) need[c]++;

    int needCnt = 0;
    for (int i = 0; i < 128; i++)
        if (need[i] > 0) needCnt++;

    vector<int> window(128, 0);
    int left = 0, valid = 0;
    int start = 0, len = INT_MAX;

    for (int right = 0; right < n; right++) {
        char c = s[right];
        window[c]++;
        // 只有 t 需要的字符、且窗口里它的数量「刚好」达标，才 +1（避免重复 +1）
        if (need[c] > 0 && window[c] == need[c]) valid++;

        // 窗口已覆盖 t，收缩 left 让它更短
        while (valid == needCnt) {
            if (right - left + 1 < len) {
                len = right - left + 1;
                start = left;
            }
            char d = s[left];
            if (need[d] > 0 && window[d] == need[d]) valid--;
            window[d]--;
            left++;
        }
    }
    return len == INT_MAX ? "" : s.substr(start, len);
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        string s;
        string t;
        string expect;
    };
    vector<TestCase> tests = {
        {"ADOBECODEBANC", "ABC", "BANC"},   // 经典用例
        {"a",             "a",   "a"},      // 整串就是答案
        {"a",             "aa",  ""},       // t 有重复字符，s 不够
        {"bbaa",          "aba", "baa"},    // t 有重复：需要两个 a、一个 b
        {"abc",           "ac",  "abc"},    // 必须包含首尾，整串才够
        {"a",             "b",   ""},       // 完全不匹配
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        string result = minWindow(tests[i].s, tests[i].t);
        bool ok = (result == tests[i].expect);
        cout << "测试 " << i + 1 << ": s=\"" << tests[i].s << "\", t=\"" << tests[i].t << "\" -> \""
             << result << "\"  (期望 \"" << tests[i].expect << "\")  "
             << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;
    return pass == (int)tests.size() ? 0 : 1;
}
