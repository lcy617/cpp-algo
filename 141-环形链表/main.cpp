#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

// 力扣 141. 环形链表
// 思路提示（动手前先想清楚再写）：
//   快慢指针——慢指针每次走一步，快指针每次走两步。
//   无环时：快指针会先走到 nullptr，循环自然结束，返回 false。
//   有环时：快指针会在环里「套圈」，迟早追上慢指针（两者相遇），返回 true。
//   想一想：为什么「有环」时快慢指针一定会在环里相遇，而不是永远差一点追不上？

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

// TODO: 在这里手写你的实现，替换掉下面的 return false;
bool hasCycle(ListNode* head) {
    // 你的代码写在这里
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return true;
    }  
    return false;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> nums;   // 链表结点值
        int pos;            // 尾结点接回的下标，-1 表示无环
        bool expect;        // 期望是否有环
    };
    vector<TestCase> tests = {
        {{3, 2, 0, -4}, 1, true},      // 尾 -4 接回下标 1（值为 2），有环
        {{1, 2},        0, true},      // 尾 2 接回下标 0（值为 1），有环
        {{1},          -1, false},     // 单结点，无环
        {{1, 2, 3, 4, 5}, -1, false},  // 无环
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        ListNode* head = buildList(tests[i].nums);
        makeCycle(head, tests[i].pos);

        bool got = hasCycle(head);
        bool ok = (got == tests[i].expect);

        cout << "测试 " << i + 1 << ": ";
        for (size_t k = 0; k < tests[i].nums.size(); k++) {
            if (k) cout << " -> ";
            cout << tests[i].nums[k];
        }
        cout << "  (尾接回下标 " << tests[i].pos << ")  ";
        cout << "结果 = " << (got ? "有环" : "无环");
        cout << "  (期望 " << (tests[i].expect ? "有环" : "无环") << ")  "
             << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;

    return pass == (int)tests.size() ? 0 : 1;
}
