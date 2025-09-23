#include <bits/stdc++.h>
#define sz(a) ((int)((a).size()))
typedef long long ll;
typedef long double ld;
using namespace std;

void solve() {
    int n;
    string a, b;
    cin >> n >> a >> b;

    int zero = 0, one = 0;
    ll make_zero = 0, make_one = 0;
    for (int i = 0; i < n; i++) {
        if (b[i] == '0') zero++;
        else one++;

        make_zero += i + 1 - zero;
        make_one += i + 1 - one;
    }


    ll ans = 0;
    zero = 0;
    one = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] == '0') zero++;
        else one++;

        ans += min(i + 1 - zero + make_zero, i + 1 - one + make_one);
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
    