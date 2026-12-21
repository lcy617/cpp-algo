# C++ 学习 + 力扣刷题

> 黑龙江科技大学 · 地质工程 研一 · 边学 C++ 边刷算法题，重拾手写代码。

## 目录结构

```
.
├── README.md            # 本文件：项目说明与导航
├── 学习背景.md          # 个人背景、目标与进度记录
├── 01-两数之和/         # 力扣 1. 两数之和
│   ├── main.cpp         #   可本地运行的完整代码（含 main + 测试）
│   └── README.md        #   题解
├── 020-有效的括号/      # 力扣 20. 有效的括号
│   ├── main.cpp
│   └── README.md
├── 206-反转链表/        # 力扣 206. 反转链表
│   ├── main.cpp
│   └── README.md
├── 21-合并两个有序链表/  # 力扣 21. 合并两个有序链表
│   ├── main.cpp
│   └── README.md
├── 283-移动零/          # 力扣 283. 移动零
│   ├── main.cpp
│   └── README.md
├── 26-删除有序数组中的重复项/  # 力扣 26. 删除有序数组中的重复项
│   ├── main.cpp
│   └── README.md
├── 27-移除元素/          # 力扣 27. 移除元素
│   ├── main.cpp
│   └── README.md
├── 88-合并两个有序数组/    # 力扣 88. 合并两个有序数组
│   ├── main.cpp
│   └── README.md
├── 977-有序数组的平方/    # 力扣 977. 有序数组的平方
│   ├── main.cpp
│   └── README.md
├── 167-两数之和II-输入有序数组/  # 力扣 167. 两数之和 II - 输入有序数组
│   ├── main.cpp
│   └── README.md
├── 15-三数之和/         # 力扣 15. 三数之和
│   ├── main.cpp
│   └── README.md
├── 03-无重复字符的最长子串/  # 力扣 3. 无重复字符的最长子串
│   ├── main.cpp
│   └── README.md
├── 438-找到字符串中所有字母异位词/  # 力扣 438. 找到字符串中所有字母异位词
│   ├── main.cpp
│   └── README.md
├── 567-字符串的排列/    # 力扣 567. 字符串的排列
│   ├── main.cpp
│   └── README.md
├── 76-最小覆盖子串/     # 力扣 76. 最小覆盖子串
│   ├── main.cpp
│   └── README.md
├── build/               # 编译产物（.exe），可随时重新编译
└── misc/                # 杂项文件
```

## 约定

每道题一个文件夹，内含：

- `main.cpp` —— 可本地运行的完整代码（含 `main` 与测试用例）
- `README.md` —— 题目说明与题解思路

## 编译运行（MinGW / g++）

```bash
# 输出名用 ASCII，避免中文文件名在 GBK 控制台下乱码
g++ 01-两数之和/main.cpp -o build/01-twosum.exe -std=c++17
./build/01-twosum.exe

g++ 020-有效的括号/main.cpp -o build/020-valid.exe -std=c++17
./build/020-valid.exe

g++ 206-反转链表/main.cpp -o build/206-reverse.exe -std=c++17
./build/206-reverse.exe

g++ 21-合并两个有序链表/main.cpp -o build/21-merge.exe -std=c++17
./build/21-merge.exe

g++ 283-移动零/main.cpp -o build/283-movezeroes.exe -std=c++17
./build/283-movezeroes.exe

g++ 26-删除有序数组中的重复项/main.cpp -o build/26-removedup.exe -std=c++17
./build/26-removedup.exe

g++ 27-移除元素/main.cpp -o build/27-removeelement.exe -std=c++17
./build/27-removeelement.exe

g++ 88-合并两个有序数组/main.cpp -o build/88-mergearray.exe -std=c++17
./build/88-mergearray.exe

g++ 977-有序数组的平方/main.cpp -o build/977-squares.exe -std=c++17
./build/977-squares.exe

g++ 167-两数之和II-输入有序数组/main.cpp -o build/167-twosum2.exe -std=c++17
./build/167-twosum2.exe

g++ 15-三数之和/main.cpp -o build/15-3sum.exe -std=c++17
./build/15-3sum.exe

g++ 03-无重复字符的最长子串/main.cpp -o build/03-longest.exe -std=c++17
./build/03-longest.exe

g++ 438-找到字符串中所有字母异位词/main.cpp -o build/438-anagrams.exe -std=c++17
./build/438-anagrams.exe

g++ 567-字符串的排列/main.cpp -o build/567-permutation.exe -std=c++17
./build/567-permutation.exe

g++ 76-最小覆盖子串/main.cpp -o build/76-minwindow.exe -std=c++17
./build/76-minwindow.exe
```

> 提示：Windows 控制台中文乱码时，代码里已调用 `SetConsoleOutputCP(CP_UTF8)`，
> 或在运行前执行 `chcp 65001`。
