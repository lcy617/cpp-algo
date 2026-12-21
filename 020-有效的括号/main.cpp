#include <iostream>
#include <stack>
#include <string>


using namespace std;

//力扣20 有效的括号
//思路： 用一个栈。
// 遇到左括号时，把 期望的右括号 压入栈
// 遇到右括号时，看栈顶是不是它，是就弹出，不是就说明不匹配
// 最后栈为空，说明所有左括号都被正确闭合

bool isValid(const string& s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(') st.push(')');
        else if (c == '[' ) st.push(']');
        else if (c == '{') st.push('}');
        else { //右括号
            if (st.empty() || st.top() != c) return false;
            st.pop();
        }
    }
    return st.empty();
}

int main(){
    string s;
    cin >> s;
    isValid(s) ? cout << "true" : cout << "false";
    return 0;
}