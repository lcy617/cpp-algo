#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

// 力扣 24. 两两交换链表中的节点
// 思路提示（动手前先想清楚再写）：
//   目标：每两个相邻结点交换位置（只改指针，不改值）。
//
//   关键套路：加哑结点 dummy，用 prev 指向「当前这一对」前面的结点。
//   每轮处理一对 first、second：
//     prev->next = second;
//     first->next = second->next;
//     second->next = first;
//   然后 prev = first（first 现在是这一对的后半，也是下一对的前驱），继续下一对。
//
//   难点：改链的顺序不能乱，否则链会断。建议先在纸上画 [1,2,3,4] 走一遍。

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
ListNode* swapPairs(ListNode* head) {
    // 你的代码写在这里
    ListNode* dummy = new ListNode(0);
    dummy->next = head;
    ListNode* prev = dummy;
    while (prev->next != nullptr && prev->next->next != nullptr) {
        ListNode* first = prev->next;
        ListNode* second = first->next;
        first->next = second->next;
        second->next = first;
        prev->next = second;
        prev = first;  // 关键：prev 前进到这一对的后半，继续处理下一对
    }   
    ListNode* newHead = dummy->next;
    delete dummy;
    return newHead;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> nums;
        vector<int> expect;
    };
    vector<TestCase> tests = {
        {{1, 2, 3, 4}, {2, 1, 4, 3}},       // 偶数
        {{1, 2, 3, 4, 5}, {2, 1, 4, 3, 5}}, // 奇数，最后一个不动
        {{1, 2}, {2, 1}},                    // 只有一对
        {{1}, {1}},                          // 单结点
        {{}, {}},                            // 空链表
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        ListNode* head = buildList(tests[i].nums);
        ListNode* got = swapPairs(head);
        vector<int> gotVec = toVector(got);
        bool ok = (gotVec == tests[i].expect);

        cout << "测试 " << i + 1 << ": ";
        if (tests[i].nums.empty()) {
            cout << "(空链表)";
        } else {
            for (size_t k = 0; k < tests[i].nums.size(); k++) {
                if (k) cout << " -> ";
                cout << tests[i].nums[k];
            }
        }
        cout << "  →  ";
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
