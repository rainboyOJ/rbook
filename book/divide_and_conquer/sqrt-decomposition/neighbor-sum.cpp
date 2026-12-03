#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> neighbors, heavy_neighbors;
vector<long long> weight, heavy_sum;
int threshold;

void set_weight(int u, long long new_weight) {
    long long delta = new_weight - weight[u];
    weight[u] = new_weight;
    for (int v : heavy_neighbors[u]) heavy_sum[v] += delta;
}

long long query(int u) {
    if (int(neighbors[u].size()) > threshold) return heavy_sum[u];

    long long answer = 0;
    for (int v : neighbors[u]) answer += weight[v];
    return answer;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;
    threshold = max(1, int(sqrt(m)));
    neighbors.resize(n + 1);
    heavy_neighbors.resize(n + 1);
    weight.resize(n + 1);
    heavy_sum.resize(n + 1);

    for (int u = 1; u <= n; u++) cin >> weight[u];
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        neighbors[u].push_back(v);
        neighbors[v].push_back(u);
    }

    for (int u = 1; u <= n; u++) {
        if (int(neighbors[u].size()) <= threshold) continue;
        for (int v : neighbors[u]) {
            // u 是重点，修改它的邻居 v 时需要同步更新 heavy_sum[u]。
            heavy_sum[u] += weight[v];
            heavy_neighbors[v].push_back(u);
        }
    }

    for (int i = 0; i < q; i++) {
        int type, u;
        cin >> type >> u;
        if (type == 1) {
            long long new_weight;
            cin >> new_weight;
            set_weight(u, new_weight);
        } else {
            cout << query(u) << '\n';
        }
    }
    return 0;
}
