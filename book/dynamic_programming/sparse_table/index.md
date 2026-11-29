---
title: ST 表
rbook:
  id: sparse_table
  pre:
    - binary_jump
    - number_pyramid
---

[[toc]]

## 学习目标

- 理解 ST 表的倍增原理
- 掌握 ST 表的预处理方法
- 掌握利用倍增跳（$O(\log n)$）与区间重叠（$O(1)$）查询区间最值
- 了解 $\lfloor \log_2 n \rfloor$ 的常见计算方式与 ST 表的适用条件

## 问题引用

[[[include: ./problem.md]]]

## 暴力解法

对于每个询问，直接枚举区间 $[l,r]$ 求最大值。单次查询时间复杂度为 $O(n)$，总时间复杂度为 $O(nq)$。

::: fold
```cpp file=./baoli.cpp
```
:::

对于 $n, q \leqslant 10^5$ 的数据规模，暴力解法会 TLE。

## 预处理

ST 表（Sparse Table，稀疏表）利用倍增思想预处理区间信息，基于以下两条性质：

1. 长度为 $2^k$（$k \geqslant 1$）的区间 $A$，可以平分为左右两段长度为 $2^{k-1}$ 的区间 $B$ 和 $C$。
2. 区间最值满足 $\max(A) = \max\{\max(B), \max(C)\}$。

不断二分后可以得到一棵树状结构，树高为 $k+1$，叶子节点对应长度为 $2^0 = 1$ 的单个元素。该过程满足无后效性，本质上是一个区间 DP。

![figure1](./images/st_figure.png "figure1")

设 $f(i,j)$ 表示从位置 $i$ 开始、长度为 $2^j$ 的区间 $[i, i + 2^j - 1]$ 的最大值。初值为 $f(i, 0) = a_i$，状态转移方程为：

$$
f(i, j) = \max\big(f(i, j - 1),\ f(i + 2^{j - 1}, j - 1)\big)
$$

实现时，枚举的指数上限取 `LOG = log2(n)` 即可。若直接把 `maxk` 写死为较大常数并循环到 `maxk`，当 `k >= 31` 时 `1 << k` 会发生 `int` 移位溢出（`int` 移位上限应控制在 `30` 以内；若确实需要 `long long` 移位 `1LL << k`，数组第二维和上限才可取到 `50` 左右）。

```cpp file=./code/snippet_st_init.cpp
```

## 倍增查询

预处理出任意 $f(i, j)$ 后，如何回答任意区间 $[l, r]$ 的最值？先考虑能否直接用 `binary jump` 的方式跳着拼接区间。

如果直接在原序列的点上跳，就会出现区间与跳跃步数不一致的问题。例如查询 $[1, 4]$：

$$
pos\ 1 \xrightarrow{2^1} pos\ 3 \xrightarrow{2^0} pos\ 4
$$

![jump error](./images/jump_error.png "jump error")

此时每条跳跃步数对应的长度和点上的值难以一一对齐。$jump(i, 1)$ 的本质是从位置 $i$ 出发走 $2^1$ 步，**相当于经过两条边**；如果把原始元素放到边上，每次跳跃恰好能覆盖 $2^k$ 条边的信息。

![jump right](./images/jump_right.png "jump right")

因此我们做一次==点转换成边==：

::: note 点转成边
1. 原数据有 $n$ 个点 $1, 2, \cdots, n$，构造有 $n+1$ 个点的新序列 $0, 1, 2, \cdots, n$。
2. 原位置 $i$ 的权值 $a_i$ 对应新图上有向边 $\langle i-1, i \rangle$ 的权值。
:::

查询 $[l, r]$ 时，只需从新序列的点 $l-1$ 出发，按 $k$ 从大到小尝试向右跳 $2^k$ 步，只要不超过 $r$ 就累加该段边上的最大值 `f[start + 1][k]`，单次查询时间复杂度为 $O(\log n)$。

::: fold 查看 binary jump 查询完整代码
```cpp file=./code/binary_jump.cpp
```
:::

## $O(1)$ 查询

倍增查询把区间拆成了若干互不重叠的 $2^k$ 段，需要 $O(\log n)$ 次合并。实际上，最值运算满足**幂等性**（即 $\max(x, x) = x$）：同一段元素被重复统计多次，并不会改变最终的最大值。

利用幂等性，我们可以用**两段允许重叠的定长区间**直接覆盖 $[l, r]$，从而做到 $O(1)$ 查询。

### 正确性证明

设查询区间长度为 $len = r - l + 1$，取 $k = \lfloor \log_2 len \rfloor$。由于 $2^k$ 保留了 $len$ 二进制下的最高位 $1$，因此有：

$$
2^k \leqslant len < 2^{k+1} = 2 \times 2^k
$$

即两段长度为 $2^k$ 的区间总长度严格大于 $len$：分别从左端点 $l$ 向右取 $2^k$ 个元素（$[l, l + 2^k - 1]$），以及从右端点 $r$ 向左取 $2^k$ 个元素（$[r - 2^k + 1, r]$），两段必然存在交集或首尾相接，完整覆盖 $[l, r]$。

![st_figure2](./images/st_figure2.png "figure2")

于是查询只需比较两段预处理好的值：

```cpp
int query(int l, int r) {
    int k = lg[r - l + 1];
    return max(f[l][k], f[r - (1 << k) + 1][k]);
}
```

## 计算 $\lfloor \log_2 n \rfloor$

C++ 标准库 `<cmath>` 自带 `std::log2(n)`（返回浮点值，赋值给 `int` 会向下截断），GCC 也提供 `<algorithm>` 中的内置函数 `std::__lg(n)`。在算法竞赛中，更常见的是以下两种无浮点误差的写法：

### 1. 递推预处理（推荐）

对于正整数 $i$，将它的二进制右移一位相当于去掉最低位，因此最高位的位置满足：

$$
lg[i] = lg[i \gg 1] + 1
$$

预处理一次后，每次查询直接 $O(1)$ 查表即可。

```cpp
int lg[maxn];

void init_lg() {
    lg[1] = 0;
    for (int i = 2; i <= n; i++) {
        lg[i] = lg[i >> 1] + 1;
    }
}
```

### 2. 使用 `__builtin_clz`

`__builtin_clz(x)` 是 GCC 内置函数，返回无符号整数 $x$ 二进制表示下前导 `0` 的个数（对于 $32$ 位 `int`，最高位 $1$ 的下标就是 `31 - __builtin_clz(x)`）。注意参数不能为 `0`。

```cpp
int fast_log2(int n) {
    return 31 - __builtin_clz(n);
}
```

::: fold 查看更多说明：使用 `<cmath>` 的 `log2`
若不想额外开数组，也可以直接调用 `<cmath>` 中的 `log2(n)`：

```cpp
#include <cmath>

int k = log2(r - l + 1);
```

需要注意的是，`std::log2` 进行的是浮点运算，在极大数据或高频率查询下可能略慢于查表与位运算，且自定义函数时应避免与 `log2` 重名。
:::

## 动画

<div class="iframe-container">
<a href="/canvas/st_table/index.html" target="_blank">新标签打开</a>
<iframe height="850" frameborder="1" src="/canvas/st_table/index.html"></iframe>
</div>

## 复杂度分析

- **预处理时间复杂度**：状态共 $O(n \log n)$ 个，每个状态转移为 $O(1)$，总时间为 $O(n \log n)$。
- **空间复杂度**：$O(n \log n)$，由二维数组 `f[maxn][maxk]` 决定。
- **查询时间复杂度**：$O(1)$。

## 适用范围与应用

ST 表适用于**静态区间上的幂等运算**查询（即满足 $f(x, x) = x$，区间重叠不影响结果）：

- **常见应用**：静态区间最值（RMQ）、区间 $\gcd$、区间按位与 / 按位或、辅助求解树上最近公共祖先（LCA 转 RMQ）或某些 DP 的区间最值转移。
- **局限性**：
  1. **不支持区间和**等非幂等运算（重叠部分会被重复计算）。
  2. **不支持动态修改**（修改单点后需要重构大量状态）。若序列需要频繁修改，应使用线段树或树状数组。

## 模板代码

```cpp file=code/st_template.cpp
```

## 推荐练习

| 题目 | 训练目标 |
| --- | --- |
| [[[p: luogu-P3865 \| P3865 ST 表与 RMQ]]] | 查询静态区间最大值，练习建表和两段覆盖。 |
| [[[p: luogu-P2880 \| P2880 Balanced Lineup]]] | 同时维护区间最大值和最小值，查询后求两者之差。 |
| [[[p: luogu-P1890 \| P1890 gcd 区间]]] | 把合并运算换成最大公因数，说明两段重叠时查询为何仍然正确。 |
| [[[p: luogu-P2048 \| P2048 超级钢琴]]] | 进阶题。用前缀和把固定左端点的最优选择转化为区间最大值查询。ST 表还需记录最值位置，供堆弹出候选后拆分区间。 |
