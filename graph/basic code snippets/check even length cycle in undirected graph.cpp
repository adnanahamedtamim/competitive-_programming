#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> dep, cov;
bool found = false;

void dfs(int u, int p, int d) {
    dep[u] = d;
    for (int v : adj[u]) {
        if (v == p) continue;
        if (dep[v] == -1) {
            dfs(v, u, d + 1);
            cov[u] += cov[v];
        } else if (dep[v] < dep[u]) {
            if ((dep[u] - dep[v] + 1) % 2 == 0) {
                found = true;
            }
            cov[u]++;
            cov[v]--;
        }
    }
    if (p != -1 && cov[u] >= 2) {
        found = true;
    }
}

bool hasevencycle(int n) {
    dep.assign(n + 1, -1);
    cov.assign(n + 1, 0);
    found = false;
    for (int i = 1; i <= n; i++) {
        if (dep[i] == -1) {
            dfs(i, -1, 0);
        }
    }
    return found;
}
