#include <bits/stdc++.h>
#define sz(a) ((int)((a).size()))
typedef long long ll;
typedef long double ld;
using namespace std;

void solve() {
    int n, k;
    cin >> n >> k;

    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    sort(a.begin(), a.end());

    vector<bool> seen(n + 1), rep(n + 1);
    int mex = 0, first = -1;
    for (int i : a) {
        if (!seen[i]) {
            seen[i] = true;
            if (mex == i) mex++;
        }
        else {
            rep[i] = true;
            if (first == -1) first = i;
        }
    }

    for (int i = 0; i < n; i++) {
        if (rep[a[i]] || a[i] > mex) a[i] = mex;
    }
    k--;

    if (first == -1 || k == 0) {
        ll sm = 0;
        for (int i : a) sm += i;
        cout << sm << "\n";
        return;
    }
    // for (int i : a) cout << i << " ";
    // cout << endl;

    int cnt = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] >= mex) {
            a[i] = first;
            cnt++;
        }
    }
    k--;

    // for (int i : a) cout << i << " ";
    // cout << endl;

    ll sm = 0;
    for (int i : a) sm += i;
    
    if (k % 2) sm += cnt;

    cout << sm << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
    