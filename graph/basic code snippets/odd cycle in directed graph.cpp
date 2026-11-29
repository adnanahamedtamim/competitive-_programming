#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj, radj;
vector<int> vis, ord, comp, col;
bool hasodd = false;

void dfs1(int u) {
    vis[u] = 1;
    for (int v : adj[u]) {
        if (!vis[v]) dfs1(v);
    }
    ord.push_back(u);
}

void dfs2(int u, int id) {
    comp[u] = id;
    for (int v : radj[u]) {
        if (comp[v] == -1) dfs2(v, id);
    }
}

void colorcheck(int u, int c) {
    col[u] = c;
    for (int v : adj[u]) {
        if (comp[v] != comp[u]) continue;
        if (col[v] == -1) {
            colorcheck(v, c ^ 1);
        } else if (col[v] == col[u]) {
            hasodd = true;
        }
    }
}

bool hasoddcycle(int n) {
    vis.assign(n + 1, 0);
    comp.assign(n + 1, -1);
    col.assign(n + 1, -1);
    ord.clear();
    hasodd = false;

    for (int i = 1; i <= n; i++) {
        if (!vis[i]) dfs1(i);
    }

    reverse(ord.begin(), ord.end());
    int scccount = 0;
    for (int u : ord) {
        if (comp[u] == -1) {
            dfs2(u, scccount++);
        }
    }

    for (int i = 1; i <= n; i++) {
        if (col[i] == -1) {
            colorcheck(i, 0);
        }
    }

    return hasodd;
}
