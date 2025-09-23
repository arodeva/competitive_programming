#include <bits/stdc++.h>
#define sz(a) ((int)((a).size()))
typedef long long ll;
typedef long double ld;
using namespace std;

int ceil(int a, int b) {
    return (a + b - 1) / b;
}

void solve() {
    int n;
    ll y;
    cin >> n >> y;

    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    int mx = 0;
    for (int i : a) mx = max(mx, i);

    vector<int> cnt(mx + 10);
    for (int i : a) cnt[i]++;
    vector<int> pref(mx + 10);

    for (int i = 1; i <= mx; i++) pref[i] = pref[i - 1] + cnt[i];

    ll ans = -1e18;
    for (int x = 2; x <= mx + 1; x++) {
        ll cur = 0;
        for (int p = 1; p <= ceil(mx, x); p++) {
            int l = (p - 1) * x + 1;
            int r = min(p * x, mx);
            ll inside = pref[r] - pref[l - 1];
            ll amt = p * inside - y * max(inside - cnt[p], 0LL);
            cur += amt;
        }
        // cout << x << " " << cur << endl;
        ans = max(ans, cur);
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
    