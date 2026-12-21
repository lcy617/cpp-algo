# 704. 二分查找

- 难度：简单
- 标签：数组、二分查找
- 链接：https://leetcode.cn/problems/binary-search/

## 题目描述

给定一个 `n` 个元素**升序**的整型数组 `nums` 和一个目标值 `target`，
写一个函数搜索 `nums` 中的 `target`。若目标值存在返回它的下标，否则返回 `-1`。

**示例 1：** `nums = [-1,0,3,5,9,12]`，`target = 9` → `4`
**示例 2：** `nums = [-1,0,3,5,9,12]`，`target = 2` → `-1`

## 核心思想

前提：**数组已经有序**（这是二分的前提，乱序用不了）。

每次取中间位置 `mid`，用 `nums[mid]` 和 `target` 比：

| 比较结果 | 说明 | 动作 |
|---|---|---|
| `nums[mid] == target` | 找到了 | 返回 `mid` |
| `nums[mid] < target` | 目标在右半边 | `left = mid + 1` |
| `nums[mid] > target` | 目标在左半边 | `right = mid - 1` |

每轮砍掉一半，所以是 O(log n)。

## 模板（先死记这一种写法）

### 写法一：左闭右闭 `[left, right]` ⭐

```cpp
int search(vector<int>& nums, int target) {
    int left = 0, right = (int)nums.size() - 1;  // 右边界是最后一个下标，区间里都可能是答案
    while (left <= right) {                       // left == right 时区间还剩一个数，必须检查
        int mid = left + (right - left) / 2;      // 防溢出写法，等价于 (left + right) / 2
        if (nums[mid] == target) return mid;
        else if (nums[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}
```

### 写法二：左闭右开 `[left, right)`（了解即可，先吃透写法一）

```cpp
int left = 0, right = (int)nums.size();  // 注意：right 是「不可达」的哨兵，取不到
while (left < right) {                   // 这里是 < 不是 <=
    int mid = left + (right - left) / 2;
    if (nums[mid] == target) return mid;
    else if (nums[mid] < target) left = mid + 1;
    else right = mid;                    // 注意：不是 mid - 1
}
return -1;
```

## 两个高频易错点 ⭐⭐

1. **循环条件是 `<=` 还是 `<`？**
   左闭右闭用 `<=`，左闭右开用 `<`。原因：闭区间里 `left == right` 时还有最后一个元素要判断；开区间里 `left == right` 时区间已经空了。

2. **边界更新是 `mid ± 1` 还是 `mid`？**
   闭区间都 `± 1`（因为 `mid` 已经检查过了，可以跳过）；开区间的右边界用 `mid`（因为 `right` 本来就取不到）。

> 口诀：**闭区间 ±1，开区间右边界不动。** 两边口径要一致，混用必错。

## 复杂度

- 时间：O(log n)
- 空间：O(1)

## 我的题解 / 心得

> 待你自己补充：用自己的话把上面模板复述一遍，比如为什么 `while` 用 `<=`、为什么 `mid` 要用 `left + (right - left) / 2`。

经典的二分查找
