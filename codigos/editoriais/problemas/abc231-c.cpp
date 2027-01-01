#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    sort(a.begin(), a.end());
    while (q--) {
        int x;
        cin >> x;
        // Posição da primeira altura >= x; dali até o fim, todas servem.
        int p = lower_bound(a.begin(), a.end(), x) - a.begin();
        cout << n - p << '\n';
    }
}
