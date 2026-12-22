#include <iostream>
#include <windows.h>
#include <string>
#include <stack>
#include <vector>
using namespace std;

// 力扣 1047. 删除字符串中的所有相邻重复项
// 思路提示（动手前先想清楚再写）：
//   目标：反复删除「两个相邻且相同」的字符，直到不能删，返回最终字符串。
//
//   套路（和 20. 有效的括号一样）：遇到能配对的就消掉。
//   遍历字符串，维护一个栈：
//     - 当前字符 == 栈顶  →  弹出栈顶（这一对消掉）
//     - 否则             →  当前字符入栈
//   最后栈里剩下的就是结果。
//
//   提示：`std::string` 可以直接当栈用——
//     push_back(c) 入栈、pop_back() 出栈、back() 看栈顶，
//     这样最后不用再倒序，代码最短（推荐先用这个写）。

// TODO: 在这里手写你的实现，替换掉下面的 return "";
string removeDuplicates(string s) {
    // 你的代码写在这里
    string stk;
    for (char c : s) {
        if (!stk.empty() && stk.back() == c) {
            stk.pop_back();
        } else {
            stk.push_back(c);
        }
    }
    return stk;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        string s;
        string expect;
    };
    vector<TestCase> tests = {
        {"abbaca", "ca"},
        {"azxxzy", "ay"},
        {"abbbca", "abca"},
        {"a", "a"},
        {"aa", ""},
        {"", ""},
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        string got = removeDuplicates(tests[i].s);
        bool ok = (got == tests[i].expect);

        cout << "测试 " << i + 1 << ": \"" << tests[i].s << "\""
             << "  →  \"" << got << "\""
             << "  (期望 \"" << tests[i].expect << "\")  "
             << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;

    return pass == (int)tests.size() ? 0 : 1;
}
