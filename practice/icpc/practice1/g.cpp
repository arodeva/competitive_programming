#include <bits/stdc++.h>
#define sz(a) ((int)((a).size()))
typedef long long ll;
typedef long double ld;
using namespace std;

const int MOD = 998244353;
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
    int result = 1;
    while (b > 0) {
        if (b % 2) result = mul(result, a);  
        a = mul(a, a);
        b /= 2;
    }
    return result;
}

int inv(int a) {
    return binpow(a, MOD - 2);
}

int choose(int a, int b) {
    if (a < b) return 0;

    return mul(fact[a], mul(inv_fact[b], inv_fact[a - b]));
}

void solve() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> a(n + 1, vector<int>(m + 1));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) cin >> a[i][j];
    }
    
    int K = static_cast<int>(sqrt(n * m));

    vector<vector<pair<int, int>>> cnt(n * m + 1);
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));
    vector<vector<int>> dp2(n + 1, vector<int>(m + 1));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            cnt[a[i][j]].push_back({i, j});
        }
    }

    vector<vector<vector<int>>> big(n * m + 1);
    vector<int> id;
    for (int i = 1; i <= n * m; i++) {
        if (sz(cnt[i]) >= K) {
            vector<vector<int>> x(n + 1, vector<int>(m + 1));
            big[i] = x;
            id.push_back(i);
        }
    }

    // dp[i][j] -> answer for (i, j) first add (i - 1, j) and (i, j - 1)
    // last_seen[x][i][j] -> for color with id x, how many paths ending at (i, j) had this color
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int x = a[i][j];
            dp[i][j] = add(dp[i][j - 1], dp[i - 1][j]);
            if (sz(cnt[x]) >= K) {
                int paths = choose((i - 1) + (j - 1), i - 1);
                paths = add(paths, -big[x][i][j - 1]);
                paths = add(paths, -big[x][i - 1][j]);
                dp[i][j] = add(dp[i][j], paths);
            }
            else {
                int paths = choose((i - 1) + (j - 1), i - 1);
                for (auto [x1, y1] : cnt[x]) {
                    if (x1 <= i && y1 <= j) paths = add(paths, -mul(dp2[x1][y1], choose((i - x1) + (j - y1), i - x1)));
                    else if (x1 > i) break;
                }
                dp[i][j] = add(dp[i][j], paths);
                dp2[i][j] = paths;
            }

            for (int k : id) {
                if (k == x) big[k][i][j] = choose((i - 1) + (j - 1), i - 1);
                else big[k][i][j] = add(big[k][i - 1][j], big[k][i][j - 1]);
            }
        }
    }

    cout << dp[n][m] << "\n";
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
    int t;
    cin >> t;
    while (t--) solve();
}
    

