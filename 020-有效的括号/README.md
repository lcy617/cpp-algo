#include <iostream>
#include <string>
#include <stack>
#include <vector>
#include <windows.h>   // Windows 控制台 UTF-8 输出，解决中文乱码
using namespace std;

// 力扣 20. 有效的括号
// 思路：用一个栈。
//   遇到左括号 ( [ { 时，把「期望出现的右括号」压进栈；
//   遇到右括号时，看栈顶是不是它——是就弹出，不是（或栈空）就说明不匹配。
//   最后栈为空，说明所有左括号都被正确闭合。
bool isValid(const string& s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(') st.push(')');
        else if (c == '[') st.push(']');
        else if (c == '{') st.push('}');
        else {                       // 是右括号
            if (st.empty() || st.top() != c) return false;
            st.pop();
        }
    }
    return st.empty();
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，否则中文乱码
    struct TestCase {
        string s;
        bool expect;
    };
    vector<TestCase> tests = {
        {"()",       true},
        {"()[]{}",   true},
        {"(]",       false},
        {"([)]",     false},
        {"{[]}",     true},
        {"",         true},
        {"(",        false},
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        bool got = isValid(tests[i].s);
        bool ok  = (got == tests[i].expect);
        cout << "测试 " << i + 1 << ": \"" << tests[i].s << "\""
             << " -> " << (got ? "true" : "false")
             << "  (期望 " << (tests[i].expect ? "true" : "false") << ")"
             << (ok ? "  [通过]" : "  [失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;
    return pass == (int)tests.size() ? 0 : 1;   // 全过返回 0，否则返回 1
}
