---
title: 二进制
rbook:
  id: binary
---

[[TOC]]

## 学习路线

```viz-dot
digraph G {
    ranksep=1;
    node[shape="rect"];
    1[label="STL <bitset>"]
    2[label="原生位操作"]
    x[label="状态压缩",fillcolor=lightblue,style=filled]
    {1,2}->x->{3,4};
    3[label="状压DP",style=dashed]
    4[label="状压线段树",style=dashed]
}
```

关于 STL 中的 `<bitset>`，请查看**语法篇**。

## 知识网络

```viz-dot
digraph G {
    //ranksep=1;
    rankdir=LR;
    node[shape="rect"];
    1[label="基本运算"];
    ">>"
        "<<"
        "|"->"1 | x = 1\n0 | x = x"
        "&"->"1 & x = x\n0 & x = 0"
        "^"->"1 ^ x = ~x\n0 ^ x = x"
        "~";

    1->"某位置0"
    1->"某位置1"
    1->"得到1的数量"
    1->"保留最低位的1:lowbit"
    1->"子集枚举:(A-1)&A"
    1->"得到一个连续1的数字(1<<n)-1"

}
```

## 二进制基础运算


**常用位运算符:**

| 运算符     | 名称     |
|------------|----------|
| `>>`       | 右移     |
| `<<`       | 左移     |
| `&`        | 按位与   |
| `|`        | 按位或   |
| `^`        | 按位异或 |
| `~`        | 按位取反 |

注意位运算的优先级都很低

### 右移特点

```c
1010 >> 1  = 101
1011 >> 1  = 101
```

 - 非负整数右移一位相当于除以 2:

```c
(n >> 1) == (n/2)
```

### 左移特点

```
1 << 0 = 1
1 << 1 = 10
```

二进制的最低位我们叫第 $0$ 位，`1 << k` 就是把 $1$ 放到第 $k$ 位（当 $k \ge 31$ 时需用 `1LL << k` 或 `1U << k`，避免有符号 `int` 溢出）。


 - 在不溢出的情况下，任何数左移一位相当于乘以 2:

```c
(n << 1) == (n * 2)
```

### 按位与特点

```
1 & 0 =0
0 & 1 =0
```

 - 任何数与$0$按位与都是$0$

```
1 & 1 = 1
0 & 1 = 0
```

 - 任何数与$1$按位与都是原来的数

**所以你可以利用这个特点来对特定位置的数进行置 $0$**
```cpp
#include <cstdio>
#include <string>
#include <iostream>
#include <cstring>
using namespace std;

// 输出末尾的 len 位二进制
string p_bin(int n,int len){
    string res;

    for(int i = len-1; i>=0;i--){
        res += (n >> i & 1) + '0';
    }

    return res;
}

int main(){
    int a = 0b1111;
    cout << "a = " << a << "\n";
    cout << p_bin(a,32) << endl;

    // 想让a的第二位置0
    a = a & (~0b100);
    cout << "a = " << a << "\n";
    cout << p_bin(a,32) << endl;

    return 0;
}
```

### 按位或特点

```
0 | 1 = 1
1 | 1 = 1
```

 - 任何数与$1$按位或都是$1$

```
0 | 0 = 0
1 | 0 = 1
```

 - 任何数与$0$按位或都是原来的数

利用这个特点对特定位置的数置$1$

```cpp
#include <cstdio>
#include <string>
#include <iostream>
#include <cstring>
using namespace std;

// 输出末尾的 len 位二进制
string p_bin(int n,int len){
    string res;

    for(int i = len-1; i>=0;i--){
        res += (n >> i & 1) + '0';
    }

    return res;
}

int main(){
    int a = 0b1000;
    cout << "a = " << a << "\n";
    cout << p_bin(a,32) << endl;

    // 想让a的第二位置1
    a |= 0b100;
    cout << "a = " << a << "\n";
    cout << p_bin(a,32) << endl;

    return 0;
}
```

### 按位异或特点

**异**或的口诀:**异**时为真.

```
1 ^ 1 = 0
0 ^ 1 = 1
```

 - 任何数与$1$进行异或都是这个数取反

```
1 ^ 0 = 1
0 ^ 0 = 0
```
 - 任何数与$0$进行异或都是这个数

利用这个性质可以快速对特定位进行取反

```cpp
#include <cstdio>
#include <string>
#include <iostream>
#include <cstring>
using namespace std;

// 输出末尾的 len 位二进制
string p_bin(int n,int len){
    string res;

    for(int i = len-1; i>=0;i--){
        res += (n >> i & 1) + '0';
    }

    return res;
}

int main(){
    int a = 0b1000;
    cout << "a = " << a << "\n";
    cout << p_bin(a,32) << endl;

    // 想让a的第二位置取反
    a ^= 0b100;
    cout << "a = " << a << "\n";
    cout << p_bin(a,32) << endl;

    return 0;
}
```


连续的异或操作可以统计1的数量是偶数个还是奇数个.

### 按位取反特点

将整数的所有二进制位逐位翻转（$0$ 变 $1$，$1$ 变 $0$），常配合按位与构造清零掩码 `~(1 << k)`。

### 如何得到连续的低位1

```
0b1111
```

你想得到连续$4$个1
```c
(1<<4)-1  == 0b1111
```

## 进阶

以下默认最低位为第 $0$ 位（从右往左数）：

- 二进制数 $x$ 第 $k$ 位置 $1$：`x = x | (1 << k)`
- 二进制数 $x$ 第 $k$ 位置 $0$：`x = x & ~(1 << k)`
- 二进制数 $x$ 低 $k$ 位取反：`x = x ^ ((1 << k) - 1)`
- 二进制数 $x$ 只保留最低位 $1$ 后的值（lowbit）：`x & (-x)`

## lowbit:得到数字只保留二进制最低位1后形成大小

核心

```c
int lowbit(int a){
    return a&(-a);
}
```

**测试**
```cpp
#include <iostream>
#include <string>
using namespace std;

// 输出末尾的 len 位二进制
string p_bin(int n, int len) {
    string res;

    for (int i = len - 1; i >= 0; i--) {
        res += (n >> i & 1) + '0';
    }

    return res;
}

int lowbit(int a) {
    return a & (-a);
}

int main() {
    for (int i = 1; i <= 10; i++) {
        cout << i << ": " << p_bin(i, 4)
             << "  lowbit: " << lowbit(i) << " " << p_bin(lowbit(i), 4) << "\n";
    }

    return 0;
}
```
## 把最低位1置0

```
n = n &(n-1);
```
## 得到二进制中1的数量


```c
int numOf1(int n){
    int cnt = 0;
    while(n){
        cnt++;
        n = n &(n-1);
    }
    return cnt;
}
```

原理:把一个整数减1后再与原来的整数按位与,得到的结果相当于是把整数和的二进制表示中最右边的1变成0.

例如: n = 7

| n | 对应二进制 | 操作后      |
|---|------------|-------------|
| 7 | 111        | 7&(7-1) = 6 |
| 6 | 110        | 6&(6-1) = 4 |
| 4 | 100        | 4&(4-1) =0  |


更好的方法（GCC / Clang 内建函数，`long long` 使用 `__builtin_popcountll`）：

```cpp
__builtin_popcount(n)
```
- [_builtin_popcount()计算二进制中多少个1_gaochao1900的专栏-CSDN博客](https://blog.csdn.net/gaochao1900/article/details/5646211)

## 子集枚举

在做**集合类动态规划的时候有重要的作用**

二进制数$A$所有的子集$S$

```
1011
```

子集:

```
1011    # 自己本身
1010    
1001
1000
0011
0010
0001
```

**代码实现**

```c
int s;
for (s=A;s;s = (s-1)&A){
    //s
}
```

原理:把一个数减1后,变成离它最近的一个较小的数,然后`&A`,只会保留相应1位置上的1,得到一个子集,然后这个子集逐次缩小.


## 其它神奇操作

### 求最高位 1 的位置

```cpp
int high_bit_pos(int n) {
    if (n == 0) return -1; // 0 没有有效位
    return 31 - __builtin_clz((unsigned int)n);
}
```

### 只保留最高位 1

```cpp
int keep_high_bit(int n) {
    if (n <= 0) return 0;
    return 1 << (31 - __builtin_clz(n));
}
```

### 判断是否是2的幂

```cpp
bool isPowerOf2(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}
```


### 是否是偶数 

```c
bool isEven(int n){
    return ~n & 1;
}
```

### 是否是奇数

```c
bool isOdd(int n){
    return n & 1;
}
```

### 是否相邻且起点为偶数

也就是判断 $l = r - 1 \land l \bmod 2 = 0$

```cpp
bool isAdjacentEvenPair(int l, int r) {
    return l < r && (l ^ 1) == r;
}
```

## 练习题目

- [[[p: luogu-B4060 | 位运算 1]]]：直接练习按位与、按位或、按位异或、按位取反、左移、右移六种基础运算。
- [[[p: luogu-B4061 | 位运算 2]]]：围绕从第 $0$ 位起算的左移、右移、取第 $b$ 位以及指定位置 $0$ 等基本位操作。
- [[[p: roj-1412 | 二进制分类]]]：统计 $1 \sim 1000$ 中各数二进制表示里 $1$ 与 $0$ 的个数，可结合右移、`lowbit` 或 `__builtin_popcount` 求解。
- [[[p: luogu-P7071 | [CSP-J 2020] 优秀的拆分]]]：判断奇偶性并将正整数按二进制位从高到低拆分为若干个 $2$ 的正整数次幂之和。
- [[[p: luogu-P1100 | 高低位交换]]]：对 $32$ 位无符号整数做高 $16$ 位与低 $16$ 位互换，练习无符号移位与按位或拼接。
- [[[p: luogu-P1469 | 找筷子]]]：利用 $a \oplus a = 0$ 与 $a \oplus 0 = a$ 的异或性质，在 $O(1)$ 额外空间内找出唯一出现奇数次的数。
- [[[p: roj-3002 | 起床困难综合症]]]：按位独立计算 `AND`/`OR`/`XOR` 序列对第 $k$ 位取 $0$ 或 $1$ 的结果，再从高位到低位贪心选择初始值。

## 下一步

用二进制整数表示集合并执行集合运算，见 [[[rbook: binary-set]]]。