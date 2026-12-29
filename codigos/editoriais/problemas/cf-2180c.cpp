#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<int> a(k, 0);
        if (k % 2 == 1) {
            a.assign(k, n);
        } else {
            int livres = 0;  // a[0..livres-1] já são menores que n
            for (int b = 29; b >= 0; b--) {
                int bit = 1 << b;
                if (n & bit) {
                    // k - 1 números recebem o bit; um fica sem
                    int sem = min(livres, k - 1);
                    for (int i = 0; i < k; i++)
                        if (i != sem) a[i] |= bit;
                    if (livres < k) livres++;
                } else {
                    // uma quantidade par de números livres recebe o bit
                    int com = livres - livres % 2;
                    for (int i = 0; i < com; i++) a[i] |= bit;
                }
            }
        }
        for (int x : a) cout << x << ' ';
        cout << '\n';
    }
}
