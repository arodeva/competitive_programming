#include <bits/stdc++.h>
#define sz(a) ((int)((a).size()))
typedef long long ll;
typedef long double ld;
using namespace std;

const int MAX_N = 2e5 + 10;
vector<int> adj[MAX_N];
ll w[MAX_N], c[MAX_N], par[MAX_N];
set<int> s[MAX_N];

void dfs(int u, int p) {
    for (int v : adj[u]) if (v != p) {
        par[v] = u;
        dfs(v, u);
    }
}

void find_color(int u, int p, ll& ans) {
    int dupli = -1;
    bool cutie = false;
    for (int v : adj[u]) if (v != p) {
        find_color(v, u, ans);

        if (sz(s[u]) < sz(s[v])) {
            swap(s[u], s[v]);
        }

        for (int x : s[v]) {
            if (s[u].count(x)) {
                if (c[u] != 0) {
                    if (c[u] != x) cutie = true;
                }
                else if (dupli == -1) dupli = x;
                else if (x != dupli) cutie = true;
            }
            else s[u].insert(x);
        }
    }
    if (cutie) {
        ans += w[u];
    }

    if (c[u] == 0) {
        if (dupli != -1) c[u] = dupli;
        else if (u == 0) c[u] = 1;
    }

    if (c[u] != 0) {
        s[u].insert(c[u]);
    }
}

void final(int u, int p) {
    if (c[u] == 0) c[u] = c[par[u]];

    for (int v : adj[u]) if (v != p) {
        final(v, u);
    }
}

void solve() {
    int n, k;
    cin >> n >> k;

    for (int i = 0; i < n; i++) cin >> w[i];
    for (int i = 0; i < n; i++) cin >> c[i];

    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b, a--, b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(0, -1);

    ll ans = 0;
    find_color(0, -1, ans);

    final(0, -1);

    cout << ans << "\n";
    for (int i = 0; i < n; i++) cout << c[i] << " ";
    cout << "\n";

    for (int i = 0; i < n; i++) {
        adj[i].clear();
        w[i] = c[i] = par[i] = 0;
        s[i].clear();
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
    