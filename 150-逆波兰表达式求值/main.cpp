#include <iostream>
#include <windows.h>
#include <string>
#include <vector>
#include <stack>
using namespace std;

// 力扣 150. 逆波兰表达式求值
// 思路提示（动手前先想清楚再写）：
//   目标：计算「逆波兰表达式」（后缀表达式）的值。
//   后缀表达式：运算符写在操作数后面，如 (2+1)*3 写成 2 1 + 3 *。
//   好处：不需要括号，也不用管优先级，从左到右扫一遍就能算。
//
//   套路：用一个栈。
//   遍历每个 token：
//     - 是数字   →  压栈
//     - 是运算符 →  弹出两个操作数：先弹的是 b（右），再弹的是 a（左），
//                  计算 a op b，把结果压回栈
//   扫完，栈顶就是结果。
//
//   提示：
//     - 判断是不是运算符：token 等于 "+" / "-" / "*" / "/" 之一。
//     - 字符串转数字：stoi(token)。
//     - 注意弹栈顺序：先弹 b 再弹 a，减法和除法是 a - b、a / b。
//     - C++ 整数除法自带「向 0 截断」，所以 / 直接用即可。

// TODO: 在这里手写你的实现，替换掉下面的 return 0;
int evalRPN(vector<string>& tokens) {
    // 你的代码写在这里
    stack<int> stk;
    for (const string& token : tokens) {
        if (token == "+" || token == "-" || token == "*" || token == "/") {
            int b = stk.top();
            stk.pop();
            int a = stk.top();
            stk.pop();
            if (token == "+") {
                stk.push(a + b);
            } else if (token == "-") {
                stk.push(a - b);
            } else if (token == "*") {
                stk.push(a * b);
            } else if (token == "/") {
                stk.push(a / b);
            }
        } else {    
            stk.push(stoi(token));
        }
    }
    return stk.top();
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<string> tokens;
        int expect;
    };
    vector<TestCase> tests = {
        {{"2", "1", "+", "3", "*"}, 9},                          // (2+1)*3
        {{"4", "13", "5", "/", "+"}, 6},                         // 4 + 13/5
        {{"10", "6", "9", "3", "+", "-11", "*", "/", "*", "17", "+", "5", "+"}, 22},
        {{"3", "11", "-"}, -8},                                  // 3 - 11
        {{"3", "11", "5", "+", "-"}, -13},                       // 3 - (11+5)
        {{"-3", "-2", "*"}, 6},                                  // 负数相乘
        {{"7", "2", "/"}, 3},                                    // 除法向 0 截断
        {{"-7", "2", "/"}, -3},                                  // 负数除法
        {{"7", "-2", "/"}, -3},                                  // 负数除法
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        int got = evalRPN(tests[i].tokens);
        bool ok = (got == tests[i].expect);

        cout << "测试 " << i + 1 << ": ";
        for (size_t k = 0; k < tests[i].tokens.size(); k++) {
            if (k) cout << " ";
            cout << tests[i].tokens[k];
        }
        cout << "  →  " << got << "  (期望 " << tests[i].expect << ")  "
             << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;

    return pass == (int)tests.size() ? 0 : 1;
}
