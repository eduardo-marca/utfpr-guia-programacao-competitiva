#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    sort(a.begin(), a.end());
    cin >> k;
    while (k--) {
        int l, r;
        cin >> l >> r;
        auto primeiro = lower_bound(a.begin(), a.end(), l);  // 1º >= l
        auto fim = upper_bound(a.begin(), a.end(), r);       // 1º > r
        cout << fim - primeiro << ' ';
    }
    cout << '\n';
}
