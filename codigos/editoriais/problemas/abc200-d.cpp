#include <bits/stdc++.h>
using namespace std;

void mostra(int conjunto) {
    cout << __builtin_popcount(conjunto);
    for (int i = 0; i < 8; i++) {
        if (conjunto >> i & 1) cout << ' ' << i + 1;
    }
    cout << '\n';
}

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    n = min(n, 8);  // 8 números já garantem uma repetição

    vector<int> visto(200, 0);  // conjunto que deu cada resto (0: nenhum)
    for (int s = 1; s < (1 << n); s++) {
        int resto = 0;
        for (int i = 0; i < n; i++) {
            if (s >> i & 1) resto = (resto + a[i]) % 200;
        }
        if (visto[resto] != 0) {
            cout << "Yes\n";
            mostra(visto[resto]);
            mostra(s);
            return 0;
        }
        visto[resto] = s;
    }
    cout << "No\n";
}
