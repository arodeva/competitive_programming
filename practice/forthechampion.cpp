#include <bits/stdc++.h>
#define sz(a) ((int)((a).size()))
typedef long long ll;
typedef long double ld;
using namespace std;

const ll MX = 1e9;

void solve() {
    int n;
    cin >> n;

    ll mx_1 = -2e9;
    ll mn_1 = 2e9;
    for (int i = 0; i < n; i++) {
        ll x, y;
        cin >> x >> y;
        mx_1 = max(mx_1, x + y);
        mn_1 = min(mn_1, y - x);
    }

    ll ans;
    cout << "? U " << MX << endl;
    cin >> ans;
    cout << "? U " << MX << endl;
    cin >> ans;
    cout << "? R " << MX << endl;
    cin >> ans;
    cout << "? R " << MX << endl;
    cin >> ans;

    ll sm = ans - 4 * MX + mx_1;

    cout << "? D " << MX << endl;
    cin >> ans;
    cout << "? D " << MX << endl;
    cin >> ans;
    cout << "? D " << MX << endl;
    cin >> ans;
    cout << "? D " << MX << endl;
    cin >> ans;

    ll diff = ans - 4 * MX - mn_1;

    cout << "! " << (sm + diff) / 2 << " " << (sm - diff) / 2 << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
    