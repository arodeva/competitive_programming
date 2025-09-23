#include <bits/stdc++.h>
#define sz(a) ((int)((a).size()))
typedef long long ll;
typedef long double ld;
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);

    for (int i = 0; i < n; i++) cin >> a[i];

    sort(a.begin(), a.end());

    map<int, int> first, last;
    for (int i = 0; i < n; i++) {
        if (!first.count(a[i])) first[a[i]] = i;
        last[a[i]] = i;
    }

    // for (int i : a) cout << i << " ";
    // cout << endl;

    int ans = 1;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (a[i] == a[j]) {
                ans = max(ans, j - i + 1);
                continue;
            }

            if ((a[i] + a[j]) % 2 == 0 && first.count((a[i] + a[j]) / 2)) {
                int med = (a[i] + a[j]) / 2;
                int cur = 2 + last[med] - first[med] + 1;
                int left = first[med] - i - 1;
                int right = j - last[med] - 1;

                // if (i == 0 && j == 9) cout << med << " " << cur << " " << left << " " << right << endl;

                if (left <= right) {
                    cur += 2 * left;
                    right -= left;
                    // we can keep adding a right element until the median shifts all the way
                    int pos = (first[med] + last[med]) / 2;
                    int most;
                    // odd
                    if (first[med] % 2 == last[med] % 2) {
                        most = (last[med] - pos) * 2 + 1;
                    }
                    else {
                        most = (last[med] - pos) * 2;
                    }

                    cur += min(right, most);
                }
                else {
                    cur += 2 * right;
                    left -= right;
                    int pos = (first[med] + last[med]) / 2;
                    int most;

                    // odd
                    if (first[med] % 2 == last[med] % 2) {
                        most = (pos - first[med]) * 2;
                    }
                    else {
                        most = (pos - first[med]) * 2 + 1;
                    }

                    cur += min(left, most);
                }

                ans = max(ans, cur);
            }
        }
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
    