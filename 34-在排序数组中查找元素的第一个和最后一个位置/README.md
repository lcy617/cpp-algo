# 34. 在排序数组中查找元素的第一个和最后一个位置

- 难度：中等
- 标签：数组、二分查找
- 链接：https://leetcode.cn/problems/find-first-and-last-position-of-element-in-sorted-array/

## 题目描述

给定一个**非递减（升序）排列**的整数数组 `nums` 和一个目标值 `target`，找出 `target` 在数组中**开始和结束的位置**。如果数组中不存在 `target`，返回 `[-1, -1]`。

要求：时间复杂度 **O(log n)**（这基本等于明示你用二分）。

**示例 1：** `nums = [5,7,7,8,8,10]`，`target = 8` → `[3, 4]`
**示例 2：** `nums = [5,7,7,8,8,10]`，`target = 6` → `[-1, -1]`
**示例 3：** `nums = []`，`target = 0` → `[-1, -1]`

## 核心思想

这题是 704 + 35 的综合：不再只找一个值，而是找**一段区间的首尾**。

思路：**做两次二分，分别找「左边界」和「右边界」**。关键改动只有一处——把 704 里「命中就 `return mid`」改成「**命中就记下，然后继续往中间缩区间**」。

| 找谁 | 命中 `target` 时 | 动作 | 结果 |
|---|---|---|---|
| 左边界（第一个） | 记下 `mid`，但**继续往左找** | `right = mid - 1` | 循环结束 `start` 就是最靠左的那个 |
| 右边界（最后一个） | 记下 `mid`，但**继续往右找** | `left = mid + 1` | 循环结束 `end` 就是最靠右的那个 |

为什么命中后还能继续缩？因为数组是升序的：同样的 `target` 一定连续排在一起，往左缩能找到更靠左的，往右缩能找到更靠右的。

## 模板（两种写法）

### 写法一：先左边界、后右边界，各循环一次 ⭐（推荐先吃透这个）

```cpp
vector<int> searchRange(vector<int>& nums, int target) {
    // 1. 找左边界：第一个 == target 的位置
    int left = 0, right = (int)nums.size() - 1;
    int start = -1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] == target) {
            start = mid;        // 记下，但继续往左找
            right = mid - 1;
        } else if (nums[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    // 2. 找右边界：最后一个 == target 的位置
    left = 0; right = (int)nums.size() - 1;
    int end = -1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] == target) {
            end = mid;          // 记下，但继续往右找
            left = mid + 1;
        } else if (nums[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return {start, end};
}
```

### 写法二：用 `lower_bound` / `upper_bound` 找「第一个 ≥」和「第一个 >」的位置（了解即可）

```cpp
// 左边界 = 第一个 >= target 的位置；右边界 = 第一个 > target 的位置再减 1
int left = lower_bound(nums.begin(), nums.end(), target) - nums.begin();
int right = upper_bound(nums.begin(), nums.end(), target) - nums.begin() - 1;
if (left <= right) return {left, right};
return {-1, -1};
```

写法二一行顶十行，但**建议先手敲写法一**——把「命中就记下、继续缩」这个手感练出来，很多二分变体（如 69、33）都靠它。

## 两个高频易错点 ⭐⭐

1. **找不到时要返回 `{-1, -1}`，不是只返回 `-1`。**
   因为返回类型是 `vector<int>`，题目要求两个数。

2. **左边界和右边界两遍循环之间，`left`、`right` 要重新初始化。**
   第一遍跑完 `left > right` 了，不重置直接跑第二遍会立即退出循环，导致 `end` 永远是 `-1`。

## 复杂度

- 时间：O(log n)（两次二分，2·log n 仍是 O(log n)）
- 空间：O(1)

## 我的题解 / 心得

> 待你自己补充：用一句话说清「为什么命中 `target` 后不能直接 return，而要记下后继续缩区间」。
我最开始尝试在找到过后，再用一个while循环找左边界和右边界。但是这样会超时，O(n)
看了题解，恍然大悟，灰常的巧妙。不过也是用的方法一。方法二我理解了就行

