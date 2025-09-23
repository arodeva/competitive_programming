#include <bits/stdc++.h>
#define sz(a) ((int)((a).size()))
typedef long long ll;
typedef long double ld;
using namespace std;

const int MAX_N = 2e5 + 10;
int a[MAX_N], b[MAX_N];
ll a_pref[MAX_N], b_pref[MAX_N];

void solve() {
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= m; i++) cin >> b[i];

    sort(a + 1, a + n + 1);
    sort(b + 1, b + m + 1);
    reverse(a + 1, a + n + 1);
    reverse(b + 1, b + m + 1);

    for (int i = 1; i <= n; i++) a_pref[i] = a_pref[i - 1] + a[i];
    for (int i = 1; i <= m; i++) b_pref[i] = b_pref[i - 1] + b[i];

    // for (int i = 1; i <= n; i++) cout << a_pref[i] << " ";
    // cout << endl;

    while (q--) {
        int x, y, z;
        cin >> x >> y >> z;

        int l = 0, r = min(x, z);
        while (r - l > 3) {
            int mid = l + (r - l) / 2;

            ll left = a_pref[mid - 1] + b_pref[min(y, z - (mid - 1))];
            ll cur = a_pref[mid] + b_pref[min(y, z - mid)];
            ll right = a_pref[mid + 1] + b_pref[min(y, z - (mid + 1))];

            if (cur >= left && cur >= right) {
                l = mid;
                r = mid;
                break;
            }
            else if (left <= cur && cur <= right) {
                l = mid;
            }
            else r = mid;
        }

        // cout << l << " " << r << endl;

        ll ans = 0;
        for (int i = l; i <= r; i++) ans = max(ans, a_pref[i] + b_pref[min(y, z - i)]);

        cout << ans << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
    