#include <iostream>
#include <windows.h>
#include <vector>
#include <deque>
using namespace std;

// 力扣 239. 滑动窗口最大值
// 思路提示（动手前先想清楚再写）：
//   目标：一个大小为 k 的窗口从左往右滑，返回每个窗口里的最大值。
//
//   暴力：每个窗口扫一遍找最大，O(n*k)，会超时。要用「单调队列」。
//
//   核心直觉：窗口里，如果左边的数比右边的数小，那左边的数「永远当不了最大」
//   （因为它会先滑出窗口）。所以遇到更大的新数时，可以放心把队尾比它小的都扔掉。
//
//   用一个双端队列 deque（存「下标」，不是值）维护「候选最大值」，队首到队尾值递减：
//     1) 弹出窗口外的下标：队首下标 < i - k + 1 就 pop_front
//     2) 弹出队尾所有值 <= nums[i] 的下标：它们永远当不了最大
//     3) 当前下标 i 入队
//     4) 窗口形成后（i >= k-1），队首下标对应的值就是当前窗口最大值
//
//   提示（deque 语法）：双端队列，两端都能进出——
//     push_back / pop_back / push_front / pop_front / front() / back()
//   队里存的是「下标」，取值用 nums[dq.front()]。

vector<int> maxSlidingWindow(vector<int>& nums, int k) {
    deque<int> dq;        // 存下标，队首到队尾对应值递减
    vector<int> res;

    for (int i = 0; i < (int)nums.size(); i++) {
        // 步骤1：弹出窗口外的下标（队首过期了）
        // TODO
        while (!dq.empty() && dq.front() < i - k + 1) {
            dq.pop_front();
        }

        // 步骤2：弹出队尾所有值 <= nums[i] 的下标（它们永远当不了最大）
        // TODO
        while (!dq.empty() && nums[dq.back()] <= nums[i]) {
            dq.pop_back();
        }
        // 步骤3：当前下标入队
        // TODO
        dq.push_back(i);
        // 步骤4：窗口形成后，队首就是当前窗口最大值
        // TODO
        if (i >= k - 1) {
            res.push_back(nums[dq.front()]);
        }
    }
    return res;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> nums;
        int k;
        vector<int> expect;
    };
    vector<TestCase> tests = {
        {{1, 3, -1, -3, 5, 3, 6, 7}, 3, {3, 3, 5, 5, 6, 7}},
        {{1}, 1, {1}},
        {{1, -1}, 1, {1, -1}},
        {{9, 11}, 2, {11}},
        {{4, -2}, 2, {4}},
        {{1, 2, 3, 4, 5}, 3, {3, 4, 5}},
        {{5, 4, 3, 2, 1}, 3, {5, 4, 3}},
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        vector<int> got = maxSlidingWindow(tests[i].nums, tests[i].k);
        bool ok = (got == tests[i].expect);

        cout << "测试 " << i + 1 << ": nums=[";
        for (size_t j = 0; j < tests[i].nums.size(); j++) {
            if (j) cout << ",";
            cout << tests[i].nums[j];
        }
        cout << "], k=" << tests[i].k << "  →  [";
        for (size_t j = 0; j < got.size(); j++) {
            if (j) cout << ",";
            cout << got[j];
        }
        cout << "]  (期望 [";
        for (size_t j = 0; j < tests[i].expect.size(); j++) {
            if (j) cout << ",";
            cout << tests[i].expect[j];
        }
        cout << "])  " << (ok ? "[通过]" : "[失败]") << endl;
        if (ok) pass++;
    }
    cout << "通过 " << pass << " / " << tests.size() << endl;

    return pass == (int)tests.size() ? 0 : 1;
}
