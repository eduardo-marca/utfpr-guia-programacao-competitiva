#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int h, w, n, q;
    cin >> h >> w >> n >> q;
    vector<int> r(n), c(n);
    for (int i = 0; i < n; i++) cin >> r[i] >> c[i];
    sort(r.begin(), r.end());
    sort(c.begin(), c.end());

    while (q--) {
        int tipo, a, b;
        cin >> tipo >> a >> b;
        const vector<int>& v = tipo == 1 ? r : c;
        // Quantos valores são <= b, menos quantos são < a.
        cout << upper_bound(v.begin(), v.end(), b) -
                    lower_bound(v.begin(), v.end(), a)
             << '\n';
    }
}
