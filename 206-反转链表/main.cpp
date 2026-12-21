using namespace std;
//定义链表节点

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}；
    ListNode(int x) : val(x), next(nullptr) {};
    ListNode(int x, ListNode *next) : val(x), next(next) {};
}

//实现翻转逻辑
ListNode* reverseList(ListNdoe* head) {
    ListNode* prev = nullptr;
    ListNode* curr = head;
    while (curr != nullptr) {
        ListNode* next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}