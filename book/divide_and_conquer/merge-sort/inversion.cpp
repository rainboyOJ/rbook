#include <iostream>
#include <vector>
using namespace std;

vector<int> a, buffer;

long long merge_sort(int l, int r) {
    if (l >= r) return 0;

    int mid = l + (r - l) / 2;
    long long answer = merge_sort(l, mid);
    answer += merge_sort(mid + 1, r);

    int i = l, j = mid + 1, pos = l;
    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) {
            buffer[pos++] = a[i++];
        } else {
            // 左半剩余的每个数都与 a[j] 构成逆序对。
            answer += mid - i + 1;
            buffer[pos++] = a[j++];
        }
    }
    while (i <= mid) buffer[pos++] = a[i++];
    while (j <= r) buffer[pos++] = a[j++];
    for (int k = l; k <= r; k++) a[k] = buffer[k];

    return answer;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    a.resize(n + 1);
    buffer.resize(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    cout << merge_sort(1, n) << '\n';
    return 0;
}
