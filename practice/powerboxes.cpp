#include <bits/stdc++.h>
#define sz(a) ((int)((a).size()))
typedef long long ll;
typedef long double ld;
using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<int> dp(n + 3), pos(n + 1), val(n + 1);

    for (int i = 1; i <= n; i++) pos[i] = i;

    for (int i = n; i >= 1; i--) {
        if (dp[i + 1] != dp[i + 2]) {
            cout << "throw " << i << endl;
            int ans;
            cin >> ans;
            if (ans == dp[i + 1] + 1) val[pos[i]] = 1;
            else val[pos[i]] = 2;
        }
    }

    for (int i = n; i >= 1; i--) {
        if (dp[pos[i]] == 0) {
            
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
    