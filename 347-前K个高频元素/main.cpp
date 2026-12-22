#include <iostream>
#include <windows.h>
#include <vector>
#include <unordered_map>
#include <queue>
#include <algorithm>
using namespace std;

// 力扣 347. 前 K 个高频元素
// 思路提示（动手前先想清楚再写）：
//   目标：找出数组中出现次数最多的前 k 个元素。
//
//   第 1 步（已写好）：用哈希表统计频率。
//     unordered_map<int,int>：数字 -> 出现次数。
//     cnt[x]++ 会自动把不存在的 key 先补成 0 再加 1。
//
//   第 2 步（你要写）：用「大顶堆」priority_queue 把频率排好序，
//   队首是出现次数最多的，弹出 k 次就是答案。
//     - priority_queue<pair<int,int>> 默认大顶堆，按 pair 的 first（出现次数）从大到小。
//     - 把 {出现次数, 数字} 塞进去，再弹 k 次，取 .second（数字）。
//
//   提示（新语法）：
//     - pair<int,int> 存一对 {freq, num}，用 {freq, num} 直接构造。
//     - for (auto& [num, freq] : cnt) 是 C++17 结构化绑定，一次拆出 key 和 value。

vector<int> topKFrequent(vector<int>& nums, int k) {
    // 第 1 步：统计频率（已写好）
    unordered_map<int, int> cnt;
    for (int x : nums) {
        cnt[x]++;
    }

    // TODO: 第 2 步——把频率塞进大顶堆，弹 k 次
    // 你的代码写在这里
    priority_queue<pair<int, int>> pq;
    for (auto& [num, freq] : cnt) {
        pq.push({freq, num});
    }
    vector<int> result;
    for (int i = 0; i < k; i++) {
        result.push_back(pq.top().second);
        pq.pop();
    }

    return result;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 让控制台按 UTF-8 显示，避免中文乱码

    struct TestCase {
        vector<int> nums;
        int k;
        vector<int> expect;
    };
    vector<TestCase> tests = {
        {{1, 1, 1, 2, 2, 3}, 2, {1, 2}},
        {{1}, 1, {1}},
        {{4, 1, 1, 1, 2, 2, 3}, 2, {1, 2}},
        {{1, 2, 2, 2, 3, 3}, 2, {2, 3}},
        {{5, 5, 5, 5, 5}, 1, {5}},
    };

    int pass = 0;
    for (size_t i = 0; i < tests.size(); i++) {
        vector<int> got = topKFrequent(tests[i].nums, tests[i].k);
        vector<int> expect = tests[i].expect;
        sort(got.begin(), got.end());       // 题目允许任意顺序，先排序再比
        sort(expect.begin(), expect.end());
        bool ok = (got == expect);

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
