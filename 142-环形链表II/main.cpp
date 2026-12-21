#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

// 力扣 142. 环形链表 II
// 思路提示（动手前先想清楚再写）：
//   分两步：
//   第一步——判环 + 找「相遇点」：快慢指针（复用 141 的逻辑），
//           有环时它们会在环内某处相遇，记下这个相遇点。
//   第二步——定位「入口」：把其中一个指针放回头结点，两个指针都改成
//           每次走一步，再次相遇的位置就是环的入口。
//
//   核心推导（想明白再动手）：
//     设 a = 头结点到入口的距离
//       b = 入口到第一次相遇点的距离
//       c = 相遇点沿环回到入口的距离
//     第一次相遇时：慢指针走了 a+b，快指针走了 a+b + k*(b+c)。
//     又因为快指针速度是慢指针的 2 倍，路程也是 2 倍，即 2*(a+b) = a+b + k*(b+c)。
//     化简这个等式，看能不能推出「a 和 c 的关系」——那就是第二步成立的依据。

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

// 用 vector 构造一条线性链表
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

// 把尾结点接到下标 pos 的结点上，形成环；pos = -1 表示不接（保持无环）
void makeCycle(ListNode* head, int pos) {
    if (head == nullptr || pos < 0) return;
    ListNode* tail = head;
    while (tail->next != nullptr) tail = tail->next;   // 找到尾结点
    ListNode* target = head;
    for (int i = 0; i < pos; i++) target = target->next;
    tail->next = target;   // 尾 -> 目标结点，成环
}

// TODO: 在这里手写你的实现，替换掉下面的 return nullptr;
ListNode* detectCycle(ListNode* head) {
    // 你的代码写在这里
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            slow = head;
            while (slow != fast) {
                slow = slow->next;
                fast = fast->next;
            }
            return slow;
        }
    }
    return nullptr;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> nums;   // 链表结点值
        int pos;            // 尾结点接回的下标 = 环入口下标；-1 表示无环
    };
    vector<TestCase> tests = {
        {{3, 2, 0, -4}, 1},     // 环入口是下标 1（值 2）
        {{1, 2},        0},     // 环入口是下标 0（值 1），整个链表成一个环
        {{1},           0},     // 单结点自环，入口是它自己
        {{1, 2, 3},     1},     // 环：2 -> 3 -> 2，入口是下标 1（值 2）
        {{1},          -1},     // 无环
        {{1, 2, 3, 4, 5}, -1},  // 无环
        {{},           -1},     // 空链表，无环
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        ListNode* head = buildList(tests[i].nums);
        makeCycle(head, tests[i].pos);

        ListNode* got = detectCycle(head);

        bool ok;
        if (tests[i].pos == -1) {
            ok = (got == nullptr);
        } else {
            ok = (got != nullptr && got->val == tests[i].nums[tests[i].pos]);
        }

        cout << "测试 " << i + 1 << ": ";
        if (tests[i].nums.empty()) {
            cout << "(空链表)";
        } else {
            for (size_t k = 0; k < tests[i].nums.size(); k++) {
                if (k) cout << " -> ";
                cout << tests[i].nums[k];
            }
        }
        cout << "  (入口下标 " << tests[i].pos << ")  ";
        cout << "入口值 = " << (got != nullptr ? to_string(got->val) : "nullptr");
        cout << "  (期望 "
             << (tests[i].pos == -1 ? "nullptr" : to_string(tests[i].nums[tests[i].pos]))
             << ")  " << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;

    return pass == (int)tests.size() ? 0 : 1;
}
