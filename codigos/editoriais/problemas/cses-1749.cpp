#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> x(n + 1);
    for (int i = 1; i <= n; i++) cin >> x[i];

    // Árvore de Fenwick com 1 em cada posição que ainda está na lista.
    // Com tudo em 1, bit[i] é o tamanho do trecho: o menor bit de i.
    vector<int> bit(n + 1);
    for (int i = 1; i <= n; i++) bit[i] = i & -i;
    int salto = 1;
    while (salto * 2 <= n) salto *= 2;

    for (int t = 0; t < n; t++) {
        int p;
        cin >> p;
        // Avança enquanto o trecho tem menos de p elementos restantes.
        int i = 0;
        for (int s = salto; s > 0; s /= 2)
            if (i + s <= n && bit[i + s] < p) {
                i += s;
                p -= bit[i];
            }
        i++;  // o p-ésimo que resta está logo depois
        cout << x[i] << ' ';
        for (int j = i; j <= n; j += j & -j) bit[j]--;  // remove
    }
    cout << '\n';
}
