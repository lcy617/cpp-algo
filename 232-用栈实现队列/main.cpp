#include <iostream>
#include <windows.h>
#include <string>
#include <stack>
using namespace std;

// 力扣 232. 用栈实现队列
// 思路提示（动手前先想清楚再写）：
//   目标：用「两个栈」实现一个先进先出（FIFO）的队列。
//   栈是后进先出（LIFO），队列是先进先出（FIFO），方向正好相反。
//
//   关键套路：用两个栈 in、out，只在需要时「倒一次」。
//     push(x)      →  直接 push 进 in。
//     pop()/peek() →  若 out 为空，就把 in 里的元素全部倒进 out
//                    （从 in 一个个 pop 出来、push 进 out），
//                    此时 out 的栈顶正好就是队首。
//     empty()      →  in 和 out 都空才算空。
//
//   直观理解：一摞盘子整个倒扣到另一摞，顺序就反一次；先进先出 = 反两次。
//   每个元素最多被倒一次，所以均摊 O(1)。
//
//   注意：pop/peek 里「只有 out 为空时才倒」，倒早了顺序会乱——这是本题的坑。

class MyQueue {
private:
    stack<int> in;   // 入队时往这里放
    stack<int> out;  // 出队时从这里拿

    // 把 in 里的元素全部倒进 out（in 变空，out 变成倒序）
    void moveInToOut() {
        while (!in.empty()) {
            out.push(in.top());
            in.pop();
        }
    }

public:
    MyQueue() {}

    void push(int x) {
        // TODO: 入队——直接放进 in
        in.push(x);
    }

    int pop() {
        // TODO: 出队——若 out 为空，先 moveInToOut；再弹出 out 栈顶并返回
        if (out.empty()) {
            moveInToOut();
        }
        int x = out.top();
        out.pop();
        return x;
    }

    int peek() {
        // TODO: 看队首——若 out 为空，先 moveInToOut；再返回 out 栈顶（不弹出）
        if (out.empty()) {
            moveInToOut();
        }
        return out.top();
    }

    bool empty() {
        // TODO: 两个栈都空才是空
        return in.empty() && out.empty();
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

    MyQueue q;

    check(q.empty(), "初始为空", pass, total);

    q.push(1); q.push(2); q.push(3);
    check(!q.empty(), "入队 1 2 3 后非空", pass, total);

    check(q.peek() == 1, "peek 返回队首 1", pass, total);
    check(!q.empty(), "peek 后仍非空", pass, total);

    check(q.pop() == 1, "出队顺序：第 1 个是 1", pass, total);
    check(q.pop() == 2, "出队顺序：第 2 个是 2", pass, total);
    check(q.peek() == 3, "peek 返回 3", pass, total);
    check(q.pop() == 3, "出队顺序：第 3 个是 3", pass, total);
    check(q.empty(), "全部出队后为空", pass, total);

    // 边入边出，验证交错操作
    q.push(10); q.push(20);
    check(q.pop() == 10, "交错：先出 10", pass, total);
    q.push(30);
    check(q.peek() == 20, "交错：peek 20", pass, total);
    check(q.pop() == 20, "交错：出 20", pass, total);
    check(q.pop() == 30, "交错：出 30", pass, total);
    check(q.empty(), "交错：最后为空", pass, total);

    cout << "通过 " << pass << " / " << total << endl;
    return pass == total ? 0 : 1;
}
