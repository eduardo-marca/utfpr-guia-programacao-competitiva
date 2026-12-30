#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    int folhas = 1 << n;
    vector<int> arv(2 * folhas), altura(2 * folhas, 0);
    for (int i = 0; i < folhas; i++) cin >> arv[folhas + i];

    auto calcula = [&](int v) {
        int a = arv[2 * v], b = arv[2 * v + 1];
        // Alturas ímpares usam OR; as pares, XOR.
        arv[v] = altura[v] % 2 == 1 ? (a | b) : (a ^ b);
    };
    for (int v = folhas - 1; v > 0; v--) {
        altura[v] = altura[2 * v] + 1;
        calcula(v);
    }

    while (m--) {
        int p, b;
        cin >> p >> b;
        int v = folhas + p - 1;
        arv[v] = b;
        for (v /= 2; v > 0; v /= 2) calcula(v);
        cout << arv[1] << '\n';
    }
}
