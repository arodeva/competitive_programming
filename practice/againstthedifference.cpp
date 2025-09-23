#include <bits/stdc++.h>
#define sz(a) ((int)((a).size()))
typedef long long ll;
typedef long double ld;
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    vector<vector<int>> pos(n + 1);
    vector<int> dp(n + 1);

    for (int i = 1; i <= n; i++) {
        dp[i] = dp[i - 1];
        pos[a[i]].push_back(i);

        if (sz(pos[a[i]]) >= a[i]) dp[i] = max(dp[i], dp[pos[a[i]][sz(pos[a[i]]) - a[i]] - 1] + a[i]);
    }

    cout << dp[n] << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
    