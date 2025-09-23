#include <bits/stdc++.h>
#define sz(a) ((int)((a).size()))
typedef long long ll;
typedef long double ld;
using namespace std;

const int MOD = 1e9 + 7;
const int MAX_N = 2e5 + 10;
int fact[MAX_N], inv_fact[MAX_N];

int mul(int a, int b) {
    return (int) ((a * 1LL * b) % MOD);
}

int add(int a, int b) {
    a += b;
    while (a >= MOD) a -= MOD;
    while (a < 0) a += MOD;
    return a;
}

int binpow(int a, int b) {
    if (b == 0) return 1;
    int ans = binpow(a, b / 2);
    ans = mul(ans, ans);
    if (b % 2) ans = mul(ans, a);
    return ans;
}

int inv(int a) {
    return binpow(a, MOD - 2);
}

int choose(int a, int b) {
    if (a < b) return 0;

    return mul(fact[a], mul(inv_fact[b], inv_fact[a - b]));
}

void solve() {
    int h, w, n;
    cin >> h >> w >> n;
    vector<pair<int, int>> a(n);
    for (int i = 0; i < n; i++) cin >> a[i].first >> a[i].second;

    sort(a.begin(), a.end());

    // dp[i] is how many ways there are to get to the i'th black cell without touching
    // any black cell before
    // then the answer is number of possible paths minus sum of all (dp[i] * ways to get from i'th cell to BR)

    vector<int> dp(n);
    for (int i = 0; i < n; i++) {
        int x1 = a[i].first, y1 = a[i].second;

        int ways = choose((x1 - 1) + (y1 - 1), (x1 - 1));
        for (int j = 0; j < i; j++) if (a[j].first <= x1 && a[j].second <= y1) {
            ways = add(ways, -mul(dp[j], choose((x1 - a[j].first) + (y1 - a[j].second), (x1 - a[j].first))));
        }
        dp[i] = ways;
    }

    int ans = choose((h - 1) + (w - 1), h - 1);

    for (int i = 0; i < n; i++) {
        ans = add(ans, -mul(dp[i], choose((h - a[i].first) + (w - a[i].second), h - a[i].first)));
    }

    cout << ans << "\n";
}

void preprocess() {
    fact[0] = 1;
    inv_fact[0] = inv(fact[0]);

    for (int i = 1; i < MAX_N; i++) {
        fact[i] = mul(fact[i - 1], i);
        inv_fact[i] = inv(fact[i]);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    preprocess();
    int t = 1;
    while (t--) solve();
}
    