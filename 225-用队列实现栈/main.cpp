#include <iostream>
#include <windows.h>
#include <string>
#include <queue>
using namespace std;

// 力扣 225. 用队列实现栈
// 思路提示（动手前先想清楚再写）：
//   目标：用「队列」实现一个后进先出（LIFO）的栈。
//   队列是先进先出（FIFO），栈是后进先出（LIFO），方向正好相反（和 232 反过来）。
//
//   套路（单队列旋转）：每次 push 完，把「前面的老元素」依次移到队尾，
//   让新来的元素顶到队首——队首就是栈顶。
//     push(x) →  先 q.push(x)，再把前 size-1 个元素依次 q.push(q.front()); q.pop();
//     pop()   →  队首就是栈顶，弹出它
//     top()   →  返回队首（不弹）
//     empty() →  队列空即栈空
//
//   直观理解：排队买票，新来的人通过把老队员一个个挪到队尾，硬是插到了队首。
//   队首 = 栈顶。
//
//   提示：q.front() 看队首、q.pop() 弹出队首、q.size() 是元素个数。

class MyStack {
private:
    queue<int> q;

public:
    MyStack() {}

    void push(int x) {
        // TODO: 先 q.push(x)，再旋转：把前 size-1 个元素依次移到队尾
        q.push(x);
        for (int i = 0; i < q.size() - 1; i++) {
            q.push(q.front());
            q.pop();
        }
    }

    int pop() {
        // TODO: 弹出队首（栈顶）并返回
        int x = q.front();
        q.pop();
        return x;
    }    

    int top() {
        // TODO: 返回队首（栈顶），不弹出
        return q.front();
    }

    bool empty() {
        // TODO: 队列空即栈空
        return q.empty();
    }
};

void check(bool ok, const string& name, int& pass, int& total) {
    total++;
    if (ok) pass++;
    cout << name << (ok ? "  [通过]" : "  [失败]") << endl;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);

    int pass = 0, total = 0;

    MyStack s;

    check(s.empty(), "初始为空", pass, total);

    s.push(1); s.push(2); s.push(3);
    check(!s.empty(), "入栈 1 2 3 后非空", pass, total);

    check(s.top() == 3, "top 返回栈顶 3", pass, total);
    check(!s.empty(), "top 后仍非空", pass, total);

    check(s.pop() == 3, "出栈顺序：第 1 个是 3", pass, total);
    check(s.pop() == 2, "出栈顺序：第 2 个是 2", pass, total);
    check(s.top() == 1, "top 返回 1", pass, total);
    check(s.pop() == 1, "出栈顺序：第 3 个是 1", pass, total);
    check(s.empty(), "全部出栈后为空", pass, total);

    // 交错操作
    s.push(10); s.push(20);
    check(s.pop() == 20, "交错：先出 20", pass, total);
    s.push(30);
    check(s.top() == 30, "交错：top 30", pass, total);
    check(s.pop() == 30, "交错：出 30", pass, total);
    check(s.pop() == 10, "交错：出 10", pass, total);
    check(s.empty(), "交错：最后为空", pass, total);

    cout << "通过 " << pass << " / " << total << endl;
    return pass == total ? 0 : 1;
}
