#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

// 力扣 19. 删除链表的倒数第 N 个结点
// 思路提示（动手前先想清楚再写）：
//   关键套路：加一个「哑结点 dummy」，让 dummy->next = head。
//     这样即使要删的是头结点，也不用特判——删掉的永远是某个结点的 next。
//
//   第一步：fast、slow 都从 dummy 出发，fast 先走 n+1 步；
//   第二步：fast、slow 一起每次走一步，直到 fast 走到末尾（fast == nullptr）；
//   第三步：此时 slow 正好停在「待删结点的前一个」上，删掉 slow->next。
//
//   最后返回 dummy->next（头结点可能被删，不能直接返回原 head）。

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

// 把链表转回 vector，方便比对结果
vector<int> toVector(ListNode* head) {
    vector<int> v;
    while (head != nullptr) {
        v.push_back(head->val);
        head = head->next;
    }
    return v;
}

// TODO: 在这里手写你的实现，替换掉下面的 return head;
ListNode* removeNthFromEnd(ListNode* head, int n) {
    // 你的代码写在这里
    ListNode* dummy = new ListNode(0);
        ListNode* fast = dummy;
        ListNode* slow = dummy;
        dummy -> next = head;
        for(int i = 0; i <= n ; i++ ){
            fast = fast -> next;
        }
        while(fast != nullptr){
            fast = fast -> next;
            slow = slow -> next;
        }
        //删除操作
        slow -> next = slow -> next -> next;
        return dummy -> next;  
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> nums;   // 链表结点值
        int n;              // 要删除倒数第 n 个结点
        vector<int> expect; // 期望的结果链表
    };
    vector<TestCase> tests = {
        {{1, 2, 3, 4, 5}, 2, {1, 2, 3, 5}},   // 删倒数第 2 个（4）
        {{1}, 1, {}},                          // 删唯一结点，变空链表
        {{1, 2}, 1, {1}},                      // 删尾结点
        {{1, 2}, 2, {2}},                      // 删头结点
        {{1, 2, 3, 4, 5}, 5, {2, 3, 4, 5}},    // n = 长度，删头结点
        {{1, 2, 3, 4, 5}, 1, {1, 2, 3, 4}},    // n = 1，删尾结点
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        ListNode* head = buildList(tests[i].nums);
        ListNode* got = removeNthFromEnd(head, tests[i].n);
        vector<int> gotVec = toVector(got);

        bool ok = (gotVec == tests[i].expect);

        cout << "测试 " << i + 1 << ": ";
        for (size_t k = 0; k < tests[i].nums.size(); k++) {
            if (k) cout << " -> ";
            cout << tests[i].nums[k];
        }
        cout << "  删倒数第 " << tests[i].n << " 个  →  ";
        if (gotVec.empty()) {
            cout << "(空链表)";
        } else {
            for (size_t k = 0; k < gotVec.size(); k++) {
                if (k) cout << " -> ";
                cout << gotVec[k];
            }
        }
        cout << "  (期望 ";
        if (tests[i].expect.empty()) {
            cout << "空链表";
        } else {
            for (size_t k = 0; k < tests[i].expect.size(); k++) {
                if (k) cout << " -> ";
                cout << tests[i].expect[k];
            }
        }
        cout << ")  " << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;

    return pass == (int)tests.size() ? 0 : 1;
}
