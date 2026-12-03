---
title: 分块思想
rbook:
  id: decompose
---

[[TOC]]


设序列长度为 $n$，块长为 $s$。若一次操作的代价由散块元素数和整块数决定，复杂度为 $O(s+n/s)$。由均值不等式可得

$$
s+\frac{n}{s}\geqslant 2\sqrt{s\cdot\frac{n}{s}}=2\sqrt n.
$$

当 $s=n/s$ 时取等。实现时选接近 $\sqrt n$ 的整数块长，两项开销均为 $O(\sqrt n)$。[[[rbook: sqrt-decomposition]]] 也通过选阈值平衡两项开销。

## 例题

[6280. 数列分块入门 4 - 题目 - LibreOJ](https://loj.ac/p/6280)

::: fold

```cpp file=./code/loj6280.cpp
```
:::

## 参考

- https://oi-wiki.org/ds/decompose/
