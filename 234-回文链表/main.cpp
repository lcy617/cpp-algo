#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

// 力扣 234. 回文链表
// 思路提示（动手前先想清楚再写）：
//   目标：判断链表是否回文（正着读 = 反着读）。
//
//   方案一（简单、费空间 O(n)）：把值拷进 vector，左右双指针从两头往中间比。
//   方案二（省空间 O(1)）：把学过的两招拼起来——
//       1) 快慢指针找中点（876 那招）：slow 走 1 步、fast 走 2 步，
//          fast 到末尾时 slow 指向中点；
//       2) 反转后半段（206 那招，下面已帮你写好 reverseList）；
//       3) 两个指针：一个从头、一个从反转后的后半段头，同步走、逐结点比较。
//   下面按方案二来写。

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

// 用 vector 构造一条线性链表，返回头结点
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

// 反转链表（就是 206 那招），返回新头结点
ListNode* reverseList(ListNode* head) {
    ListNode* prev = nullptr;
    ListNode* cur = head;
    while (cur != nullptr) {
        ListNode* next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}

// TODO: 在这里手写你的实现，替换掉下面的 return true;
bool isPalindrome(ListNode* head) {
    // 你的代码写在这里
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode* secondHalf = reverseList(slow);
    while (secondHalf != nullptr) {
        if (head->val != secondHalf->val) {
            return false;
        }
        head = head->next;
        secondHalf = secondHalf->next;
    }
    return true;   
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> nums;
        bool expect;
    };
    vector<TestCase> tests = {
        {{1, 2, 2, 1}, true},       // 偶数回文
        {{1, 2, 3, 2, 1}, true},    // 奇数回文
        {{1, 2}, false},            // 不是回文
        {{1, 2, 3}, false},         // 不是回文
        {{1}, true},                // 单结点
        {{1, 1}, true},             // 两个相同
        {{1, 2, 1}, true},          // 奇数回文
        {{}, true},                 // 空链表
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        ListNode* head = buildList(tests[i].nums);
        bool got = isPalindrome(head);
        bool ok = (got == tests[i].expect);

        cout << "测试 " << i + 1 << ": ";
        if (tests[i].nums.empty()) {
            cout << "(空链表)";
        } else {
            for (size_t k = 0; k < tests[i].nums.size(); k++) {
                if (k) cout << " -> ";
                cout << tests[i].nums[k];
            }
        }
        cout << "  →  是否回文 = " << (got ? "true" : "false")
             << "  (期望 " << (tests[i].expect ? "true" : "false") << ")  "
             << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;

    return pass == (int)tests.size() ? 0 : 1;
}
