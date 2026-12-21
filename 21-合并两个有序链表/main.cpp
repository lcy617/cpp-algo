#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

// 力扣 21. 合并两个有序链表
// 思路提示（动手前先想清楚再写）：
//   用两个指针分别指向 l1、l2 的当前结点；
//   新建一个「哑结点 dummy」和一个尾指针 tail（初始都指向 dummy）。
//   每次比较两条链表当前结点的值，把较小的结点接到 tail 后面，再让对应指针后移。
//   当其中一条链表走完，把另一条剩下的一整段接到 tail 后面。
//   最后返回 dummy->next（dummy 本身不是真实数据结点，只是占位）。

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

// 判断两条链表是否相等
bool listEquals(ListNode* a, ListNode* b) {
    while (a != nullptr && b != nullptr) {
        if (a->val != b->val) return false;
        a = a->next;
        b = b->next;
    }
    return a == nullptr && b == nullptr;
}

// TODO: 在这里手写你的实现，替换掉下面的 return nullptr;
ListNode* mergeTwoLists(ListNode* l1, ListNode* l2) {
    // 提示：
    //   1. ListNode* dummy = new ListNode(0);
    //   2. ListNode* tail = dummy;
    //   3. while (l1 != nullptr && l2 != nullptr) { 比较 l1->val 和 l2->val ... }
    //   4. 循环结束后 tail->next = (l1 != nullptr) ? l1 : l2;
    //   5. return dummy->next;
    ListNode *dummy = new ListNode(0);
    ListNode *tail = dummy;
    while (l1 != nullptr && l2 != nullptr) {
        if (l1->val < l2->val) {
            tail->next = l1;
            l1 = l1->next;
            tail = tail->next;
        } else {
            tail->next = l2;
            l2 = l2->next;
            tail = tail->next;
        }
    }
    tail->next = (l1 != nullptr) ? l1 : l2;
    return dummy->next;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> a;
        vector<int> b;
        vector<int> expect;
    };
    vector<TestCase> tests = {
        {{1, 2, 4}, {1, 3, 4}, {1, 1, 2, 3, 4, 4}},
        {{},        {},        {}},
        {{},        {0},       {0}},
        {{5},       {1, 2, 4}, {1, 2, 4, 5}},
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        ListNode* l1     = buildList(tests[i].a);
        ListNode* l2     = buildList(tests[i].b);
        ListNode* expect = buildList(tests[i].expect);

        ListNode* got = mergeTwoLists(l1, l2);
        bool ok = listEquals(got, expect);

        cout << "测试 " << i + 1 << ": ";
        printList(got);
        cout << "  (期望 ";
        printList(expect);
        cout << ")  " << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;

    // 简单示例：结点内存交给程序结束时操作系统回收，这里暂不手动 delete
    return pass == (int)tests.size() ? 0 : 1;
}
