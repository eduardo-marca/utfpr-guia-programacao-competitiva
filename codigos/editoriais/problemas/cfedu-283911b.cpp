#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> a(n + 1);  // posições de 1 a n, como no enunciado
    for (int i = 1; i <= n; i++) cin >> a[i];
    while (k--) {
        int x;
        cin >> x;
        int l = 0, r = n + 1;  // a[l] <= x e a[r] > x (0 e n+1 imaginários)
        while (r - l > 1) {
            int m = (l + r) / 2;
            if (a[m] <= x) l = m;
            else r = m;
        }
        cout << l << '\n';
    }
}
