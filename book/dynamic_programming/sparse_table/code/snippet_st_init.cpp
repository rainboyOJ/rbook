// ST 表预处理（倍增 DP）
#include <algorithm>
#include <cmath>
using namespace std;

const int maxn = 1e5 + 5;
const int maxk = 20; // n <= 1e5 时 log2(n) < 17；int 移位上限不超过 30，long long 可取 50

int f[maxn][maxk]; // dp 数组
int n;             // 区间总长度
int a[maxn];       // 原始数组

void init_st() {
    // 边界：长度为 2^0 = 1 的区间最值就是自身
    for (int i = 1; i <= n; i++)
        f[i][0] = a[i];

    // 使用 <cmath> 的 log2(n) 计算最大幂次，避免 k 过大导致 1 << k 溢出
    int LOG = log2(n);
    for (int k = 1; k <= LOG; k++) {
        // i + (1 << k) <= n + 1 等价于右端点 i + (1 << k) - 1 <= n，防止越界
        for (int i = 1; i + (1 << k) <= n + 1; i++) {
            f[i][k] = max(f[i][k - 1], f[i + (1 << (k - 1))][k - 1]);
        }
    }
}
