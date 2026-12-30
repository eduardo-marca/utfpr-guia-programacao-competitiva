#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1, 0);
    vector<int> positivos;  // índices i com a[i] >= 1, cada um uma vez
    int x_total = 0;        // XOR de todos os valores

    while (q--) {
        int tipo;
        cin >> tipo;
        if (tipo == 1) {
            int x;
            cin >> x;
            if (a[x] == 0) positivos.push_back(x);
            x_total ^= a[x];  // tira o valor antigo
            a[x]++;
            x_total ^= a[x];  // põe o novo
        } else {
            // Diminui só os positivos e mantém na lista os que não zeraram.
            size_t ficam = 0;
            for (int i : positivos) {
                x_total ^= a[i];
                a[i]--;
                x_total ^= a[i];
                if (a[i] > 0) positivos[ficam++] = i;
            }
            positivos.resize(ficam);
        }
        cout << x_total << '\n';
    }
}
