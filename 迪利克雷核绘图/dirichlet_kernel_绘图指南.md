# 狄利克雷核（Dirichlet Kernel）绘图指南

## 一、这个函数是什么

它的名字叫「狄利克雷核」，记作 D_N(ω)，N 是一个正整数（比如 1、3、5、10）。

用文字描述公式：

```
D_N(ω) = sin[ (N + 0.5) × ω ] ÷ sin( 0.5 × ω )
```

也就是：

- 分子 = sin 里面是 (N + 0.5) 乘以 ω
- 分母 = sin 里面是 0.5 乘以 ω
- 最后分子除以分母

用 Python 代码写就是：

```python
def dirichlet(w, N):
    # w 是自变量 ω，N 是那个整数
    return np.sin((N + 0.5) * w) / np.sin(0.5 * w)
```

## 二、最容易出错的地方（务必先看）

### 坑 1：当 ω = 0 时，分子分母都是 0

把 ω=0 代进去：

- 分子：sin((N+0.5)×0) = sin(0) = 0
- 分母：sin(0.5×0) = sin(0) = 0

0 ÷ 0 在 Python 里会得到 `nan`（不是一个数），画出来的图在中间会出现一个缺口或断线。

**正确做法**：ω=0 时这个函数的值其实是 `2N + 1`。所以要在代码里单独处理：

```python
def dirichlet(w, N):
    w = np.asarray(w, dtype=float)
    # 先照常算
    result = np.sin((N + 0.5) * w) / np.sin(0.5 * w)
    # 分母非常接近 0 的地方，把值改成 2N+1
    result = np.where(np.abs(np.sin(0.5 * w)) < 1e-12, 2 * N + 1, result)
    return result
```

`np.where` 的意思是：满足条件（分母接近0）的地方取 `2N+1`，其他地方取正常算出来的 `result`。

### 坑 2：采样点太少，图画成锯齿

N 越大，这个函数在 ω=0 附近抖得越厉害。如果采样点太少（比如只有 100 个点），画出来会严重走样。

**正确做法**：采样点至少 2000 个。

```python
w = np.linspace(-np.pi, np.pi, 2000)
```

## 三、画图完整思路（分 4 步）

### 第 1 步：导入库

```python
import numpy as np
import matplotlib.pyplot as plt
```

### 第 2 步：定义函数（带上坑1的处理）

```python
def dirichlet(w, N):
    w = np.asarray(w, dtype=float)
    result = np.sin((N + 0.5) * w) / np.sin(0.5 * w)
    result = np.where(np.abs(np.sin(0.5 * w)) < 1e-12, 2 * N + 1, result)
    return result
```

### 第 3 步：生成 ω 的取值（横坐标）

```python
w = np.linspace(-np.pi, np.pi, 20000)
```

范围是 -π 到 +π（约 -3.14159 到 +3.14159）。

### 第 4 步：画多条曲线对比不同 N

```python
for N in [1, 3, 5, 10]:
    plt.plot(w, dirichlet(w, N), label=f"N={N}")

plt.legend()               # 显示图例
plt.xlabel("w")            # 横轴标签
plt.ylabel("D_N(w)")       # 纵轴标签
plt.title("Dirichlet kernel")
plt.show()
```

## 四、画完你应该看到的规律

1. **中心最高点**：在 ω=0 处，高度是 `2N+1`。
   - N=1 时是 3
   - N=3 时是 7
   - N=5 时是 11
   - N=10 时是 21
   
   N 越大，中间的尖峰越高。

2. **尖峰越窄**：N 越大，中间那个尖峰越瘦。

3. **两侧在上下抖动**：离开中心后，曲线在 0 的上下反复振荡，N 越大抖得越快。

4. 在 ω 接近 +π 和 -π 的地方，还能看到抖动（这和「吉布斯现象」有关，先不用管）。

## 五、进阶：N 很大时怎么看主瓣

N 很大（比如 N=50）时，如果把 ω 画满 -π 到 +π，中间的尖峰会挤在一起看不清。这时可以单独把 ω 的范围缩小，只看中心：

```python
w = np.linspace(-0.5, 0.5, 2000)
plt.plot(w, dirichlet(w, 50))
plt.show()
```

## 六、先做一个小测试，验证函数对不对

在正式画图前，先打印几个值检查一下：

```python
print(dirichlet(np.array([0.0]), 3))      # 应该输出 [7.]
print(dirichlet(np.array([0.5]), 3))      # 一个普通值，自己手算验证
```

ω=0 时输出 7，说明坑1处理对了。

---

按照上面的步骤写代码，如果遇到报错或者画出来的图不对，把代码和报错贴给我。

---

## 七、进阶：每个 N 画两张图（时域 + 频域）

### 7.1 时域图长什么样

D_N(ω) 是一个「频谱」（频域），它对应的「时域信号」是一个离散的矩形窗：

- 在 n = -N 到 n = N 这 2N+1 个整数位置上，值都是 1；
- 其他位置都是 0。

用文字公式：

```
d_N[n] = 1 ，当 -N <= n <= N
d_N[n] = 0 ，其他 n
```

### 7.2 为什么时域是矩形窗

D_N(ω) 可以展开成一串余弦求和：

```
D_N(ω) = 1 + 2cos(ω) + 2cos(2ω) + ... + 2cos(Nω)
       = e^(-iNω) + ... + e^(i·0·ω) + ... + e^(iNω)
```

每一项 `e^(ikω)` 在时域里就是「位置 n=k 处的一个单位脉冲」。把它们全加起来，就得到：从 -N 到 N，每个整数位置放一个高度为 1 的脉冲 —— 这就是矩形窗。

所以这对关系是：

- **时域**：矩形窗（-N 到 N 都是 1）
- **频域**：狄利克雷核 D_N(ω)

一个很好的呼应：频域中心 D_N(0) = 2N+1，正好等于时域脉冲的总个数 2N+1（从 -N 到 N 一共有 2N+1 个点）。

### 7.3 代码：用 subplot 画上下两张子图

```python
for N in [1, 3, 5, 10]:
    # 创建一个图，里面分上下两个子图
    fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(8, 6))

    # ---- 上图：频域 ----
    w = np.linspace(-np.pi, np.pi, 2000)
    ax1.plot(w, dirichlet(w, N))
    ax1.set_title(f"N={N}  频域")
    ax1.set_xlabel("w")
    ax1.set_ylabel("D_N(w)")

    # ---- 下图：时域（离散脉冲，用 stem 画） ----
    n = np.arange(-N, N + 1)     # 得到 -N, -N+1, ..., N
    d = np.ones_like(n)          # 每个位置的值都是 1
    ax2.stem(n, d, basefmt=" ")
    ax2.set_title(f"N={N}  时域")
    ax2.set_xlabel("n")
    ax2.set_ylabel("d_N[n]")
    ax2.set_ylim(0, 1.5)         # 固定纵轴范围，让柱子高度清楚

    plt.tight_layout()           # 自动调整子图间距，避免标签重叠
    plt.show()
```

### 7.4 关于 stem 的提醒

`ax2.stem(...)` 是画离散序列的标准方式（一根根竖线顶个小圆点）。

如果你的 matplotlib 版本较新，`stem` 报错或警告，就换成柱状图，效果一样能看：

```python
ax2.bar(n, d, width=0.8)
```

### 7.5 一个更简洁的画法（可选）

如果不想每次 `plt.show()` 弹窗，可以先把所有 N 的图都画在一个大图里（左右对比时域频域），但新手建议先用上面的循环，一张一张看，容易理解。

