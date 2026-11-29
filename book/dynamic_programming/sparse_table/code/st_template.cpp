#include <iostream>
#include <algorithm>
using namespace std;

const int maxn = 1e5 + 5;
const int maxk = 20; // n <= 1e5 时 log2(n) < 17；int 移位上限不超过 30，long long 可取 50

int n, q;
int a[maxn];
int f[maxn][maxk];
int lg[maxn];

// 预处理 lg[i] = floor(log2(i))
void init_lg() {
    lg[1] = 0;
    for (int i = 2; i <= n; i++)
        lg[i] = lg[i >> 1] + 1;
}

// 初始化 ST 表
void init_st() {
    for (int i = 1; i <= n; i++)
        f[i][0] = a[i];

    int LOG = lg[n];
    for (int k = 1; k <= LOG; k++) {
        for (int i = 1; i + (1 << k) - 1 <= n; i++) {
            f[i][k] = max(f[i][k - 1], f[i + (1 << (k - 1))][k - 1]);
        }
    }
}

int query(int l, int r) {
    int k = lg[r - l + 1];
    return max(f[l][k], f[r - (1 << k) + 1][k]);
}

int main() {
    cin >> n >> q;
    for (int i = 1; i <= n; i++)
        cin >> a[i];

    init_lg();
    init_st();

    for (int i = 1; i <= q; i++) {
        int l, r;
        cin >> l >> r;
        cout << query(l, r) << '\n';
    }
    return 0;
}
