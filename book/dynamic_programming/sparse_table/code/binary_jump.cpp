#include <iostream>
#include <algorithm>
#include <cmath>
using namespace std;

const int maxn = 1e5 + 5;
const int maxk = 20; // n <= 1e5 时 log2(n) < 17；int 移位上限不超过 30，long long 可取 50

int f[maxn][maxk];
int n, q;
int a[maxn];

void init_st() {
    for (int i = 1; i <= n; i++)
        f[i][0] = a[i];

    int LOG = log2(n);
    for (int k = 1; k <= LOG; k++) {
        for (int i = 1; i + (1 << k) <= n + 1; i++) {
            f[i][k] = max(f[i][k - 1], f[i + (1 << (k - 1))][k - 1]);
        }
    }
}

// 在新数据上位置 pos 是否可达
bool can_reach(int pos, int end) {
    if (pos > n) return false;
    return pos <= end;
}

// 从新位置 x 跳跃 2^j 步对应的区间最值
int max_val(int x, int j) {
    return f[x + 1][j];
}

// 利用 binary jump 查询区间 [l, r] 的最值，单次 O(log n)
int query(int l, int r) {
    int start = l - 1; // 在新数据上的起点
    int LOG = log2(n);

    int ans = a[l];
    for (int k = LOG; k >= 0; k--) {
        int new_pos = start + (1 << k);
        if (can_reach(new_pos, r)) {
            ans = max(ans, max_val(start, k));
            start += (1 << k);
        }
    }
    return ans;
}

int main() {
    cin >> n >> q;
    for (int i = 1; i <= n; i++)
        cin >> a[i];

    init_st();

    for (int i = 1; i <= q; i++) {
        int l, r;
        cin >> l >> r;
        cout << query(l, r) << '\n';
    }
    return 0;
}
