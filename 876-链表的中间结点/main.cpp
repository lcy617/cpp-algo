#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

// 力扣 876. 链表的中间结点
// 思路提示（动手前先想清楚再写）：
//   快慢指针——慢指针每次走一步，快指针每次走两步，
//   当快指针走到末尾时，慢指针正好在中间。
//   想一想：链表长度为偶数时（如 1->2->3->4），返回哪一个中间结点？

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

// 用 vector 构造链表，方便写测试用例
ListNode* buildList(const vector<int>& nums) {
    ListNode* dummy = new ListNode(0);
    ListNode* tail = dummy;
    for (int x : nums) {
        tail->next = new ListNode(x);
        tail = tail->next;
    }
    ListNode* head = dummy->next;
    delete dummy;
    return head;
}

// 打印链表：1 -> 2 -> 3 -> null
void printList(ListNode* head) {
    for (ListNode* p = head; p != nullptr; p = p->next) {
        cout << p->val;
        if (p->next != nullptr) cout << " -> ";
    }
    cout << " -> null";
}

// TODO: 在这里手写你的实现，替换掉下面的 return head;
ListNode* middleNode(ListNode* head) {
    // 你的代码写在这里
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> nums;   // 输入的链表
        int expect;         // 期望的中间结点值
    };
    vector<TestCase> tests = {
        {{1, 2, 3, 4, 5},    3},   // 奇数长度，中间是 3
        {{1, 2, 3, 4, 5, 6}, 4},   // 偶数长度，题目要求返回第二个中间结点（4）
        {{1},                1},   // 只有一个结点
        {{1, 2},             2},   // 两个结点，第二个中间结点是 2
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        ListNode* head = buildList(tests[i].nums);

        ListNode* got = middleNode(head);
        bool ok = (got != nullptr && got->val == tests[i].expect);

        cout << "测试 " << i + 1 << ": ";
        printList(head);
        cout << "  中间结点 = " << (got != nullptr ? to_string(got->val) : "nullptr");
        cout << "  (期望 " << tests[i].expect << ")  " << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;

    // 简单示例：结点内存交给程序结束时操作系统回收，这里暂不手动 delete
    return pass == (int)tests.size() ? 0 : 1;
}
