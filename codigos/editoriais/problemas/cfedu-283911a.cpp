#include <bits/stdc++.h>
using namespace std;

bool existe(const vector<int>& a, int x) {
    int l = 0, r = (int)a.size() - 1;  // x só pode estar em a[l..r]
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (a[m] == x) return true;
        if (a[m] < x) l = m + 1;  // x está depois de m
        else r = m - 1;           // x está antes de m
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    while (k--) {
        int x;
        cin >> x;
        cout << (existe(a, x) ? "YES" : "NO") << '\n';
    }
}
