#include <bits/stdc++.h>
#define sz(a) ((int)((a).size()))
typedef long long ll;
typedef long double ld;
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<ll> h(n + 1);
    for (int i = 1; i <= n; i++) cin >> h[i];

    vector<ll> dp(n + 2);
    dp[0] = 0;
    dp[1] = h[1];

    for (int i = 2; i <= n; i++) dp[i] = min(dp[i - 1] + h[i] - 1, 
                                            dp[i - 2] + h[i - 1] + max(0LL, h[i] - (i - 1)));

    // dp1[i] : min to kill monsters i..n if the ith monster is the bottom one
    // dp2[i] : min to kill monsters i..n
    // dp1[i] = 


    cout << dp[n] << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
    