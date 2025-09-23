#include <bits/stdc++.h>
#define sz(a) ((int)((a).size()))
typedef long long ll;
typedef long double ld;
using namespace std;

void solve() {
    int n, times;
    cin >> n >> times;
    vector<int> a(n), b(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];

    ll val = 0;
    for (int i = 0; i < n; i++) val += abs(a[i] - b[i]);
    ll ans = LLONG_MAX;

    vector<int> ind(n);
    iota(ind.begin(), ind.end(), 0);
    sort(ind.begin(), ind.end(), [&](int x, int y) {
        return a[x] < a[y];
    });
    
    for (int i = 1; i < n; i++) {
        int j = ind[i], k = ind[i - 1];

        ans = min(ans, max(val, val - abs(a[j] - b[j]) - abs(a[k] - b[k]) + abs(a[j] - b[k]) + abs(a[k] - b[j])));
    }

    cout << ans << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
    