# 367. 有效的完全平方数

- 难度：简单
- 标签：数学、二分查找
- 链接：https://leetcode.cn/problems/valid-perfect-square/

## 题目描述

给定一个正整数 `num`，判断它是不是**完全平方数**（存在整数 `r`，使得 `r² = num`），返回 `true` / `false`。

**示例 1：** `num = 16` → `true`（4² = 16）
**示例 2：** `num = 14` → `false`

## 核心思想

和 69 的区别：69 是「找边界」（最大的 `r` 使 `r² ≤ x`），367 是「**找精确匹配**」，更接近 704 的模板——命中就 `return true`。

| `mid²` 与 `num` | 动作 |
|---|---|
| `mid² == num` | `return true` |
| `mid² < num` | `left = mid + 1` |
| `mid² > num` | `right = mid - 1` |

循环结束没命中就 `return false`。

## 易错点 ⭐

`mid * mid` 溢出 int，转 `long long`：`long long sq = (long long)mid * mid;`

## 复杂度

- 时间：O(log num)
- 空间：O(1)

## 我的题解 / 心得

> 待你自己补充。
经典题目
