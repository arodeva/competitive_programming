#include <bits/stdc++.h>
#define sz(a) ((int)((a).size()))
typedef long long ll;
typedef long double ld;
using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<ll> a(n + 3);
    for (int i = 1; i <= n; i++) cin >> a[i];

    ll ans = 0;
    for (int i = 1; i < n; i += 2) {
        ll change = max(0LL, a[i] + a[i + 2] - a[i + 1]);
        ans += change;
        a[i + 2] = max(a[i + 2] - change, 0LL);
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
    