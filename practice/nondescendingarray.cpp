#include <bits/stdc++.h>
#define sz(a) ((int)((a).size()))
typedef long long ll;
typedef long double ld;
using namespace std;

const int MOD = 998244353;

void solve() {
    int n;
    cin >> n;

    vector<int> a(n), b(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];

    vector<vector<int>> dp(n, vector<int>(2));
    dp[0][0] = 1;
    dp[0][1] = 1;

    for (int i = 1; i < n; i++) {
        if (a[i] >= a[i - 1] && b[i] >= b[i - 1]) {
            (dp[i][0] += dp[i - 1][0]) %= MOD;
            (dp[i][1] += dp[i - 1][1]) %= MOD;
        }
        if (a[i] >= b[i - 1] && b[i] >= a[i - 1]) {
            (dp[i][0] += dp[i - 1][1]) %= MOD;
            (dp[i][1] += dp[i - 1][0]) %= MOD;
        } 
    }

    int ans = (dp[n - 1][0] + dp[n - 1][1]) % MOD;
    cout << ans << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
    