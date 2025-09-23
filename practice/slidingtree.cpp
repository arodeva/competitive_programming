#include <bits/stdc++.h>
#define sz(a) ((int)((a).size()))
typedef long long ll;
typedef long double ld;
using namespace std;

vector<vector<int>> adj;
vector<int> par, dist;

void dfs(int u, int p, int& far) {
    if (dist[u] > dist[far]) far = u;
    for (int v : adj[u]) if (v != p) {
        par[v] = u;
        dist[v] = dist[u] + 1;
        dfs(v, u, far);
    }
}

void solve() {
    int n;
    cin >> n;

    adj.clear();
    adj.resize(n);

    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b, a--, b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    par.clear(); par.resize(n);
    dist.clear(); dist.resize(n);

    int x = 0;
    dfs(0, -1, x);

    dist[x] = 0;
    par[x] = -1;
    int y = 0;
    dfs(x, -1, y);

    vector<int> path;
    int cur = y;
    while (cur != x) {
        path.push_back(cur);
        cur = par[cur];
    }
    path.push_back(x);

    int a, b, c;
    a = b = c = -1;

    for (int i = 1; i < sz(path) - 1; i++) {
        for (int j : adj[path[i]]) if (j != path[i - 1] && j != path[i + 1]) {
            a = path[i - 1];
            b = path[i];
            c = j;
            break;
        }
    }

    if (a == -1) cout << -1 << "\n";
    else cout << a + 1 << " " << b + 1 << " " << c + 1 << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
    