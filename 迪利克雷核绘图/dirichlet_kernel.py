import numpy as np
import matplotlib.pyplot as plt

#定义函数
def dirichlet(w,N):
    w = np.asarray(w,dtype = float)
    result = np.sin((N+1/2)*w)/np.sin(w/2)
    return result
#生成w的取值，横坐标
w = np.linspace(-np.pi,np.pi,10000)

# for N in [1,5,10,20,50]:
#     plt.plot(w,dirichlet(w,N),label = f"N = {N}")

# plt.legend()    #显示图例
# plt.xlabel("w")     #横轴标签
# plt.ylabel("D_N(w)")     #纵轴标签
# plt.title("Dirichlet Kernel")     #标题
# plt.show()



for N in [50, 3, 5, 10]:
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