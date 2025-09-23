#include <bits/stdc++.h>
#define sz(a) ((int)((a).size()))
typedef long long ll;
typedef long double ld;
using namespace std;

bool r = true;

void solve() {
    int n;
    cin >> n;

    vector<vector<int>> big(n + 1);

    int mx = 0;
    for (int i = 1; i <= n; i++) {
        cout << "? " << i << " " << n << " ";
        for (int j = 1; j <= n; j++) cout << j << " ";
        cout << endl;
        int ans;
        cin >> ans;
        if (ans == -1) {
            r = false;
            return;
        }

        mx = max(mx, ans);
        big[ans].push_back(i);
    }

    vector<int> path = {big[mx][0]};

    for (int i = mx - 1; i >= 1; i--) {
        int cur = path.back();

        bool found = false;
        for (int j : big[i]) {
            cout << "? " << cur << " " << 2 << " " << cur << " " << j << endl;
            int ans;
            cin >> ans;
            if (ans == -1) {
                r = false;
                return;
            }

            if (ans == 2) {
                path.push_back(j);
                found = true;
                break;
            }
        }
        assert(found);
    }

    cout << "! " << mx << " ";
    for (int i : path) cout << i << " ";
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t-- && r) solve();
}
    