#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vll = vector<ll>;

// SBC 2023 F (Férias Cansativas): simulação com um índice em cada
// lista. O(c + r).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll d;
    int c, r;
    cin >> d >> c >> r;
    vll cansa(c), anima(r);
    for (ll& x : cansa) cin >> x;
    for (ll& x : anima) cin >> x;
    int i = 0, j = 0;
    while (true) {
        if (i < c && cansa[i] <= d) d -= cansa[i++];
        else if (j < r) d += anima[j++];
        else break;                    // não cabe e não há como recuperar
    }
    cout << i + j << '\n';
}
