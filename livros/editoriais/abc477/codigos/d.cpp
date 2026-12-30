#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    string cor(n, 'a');                // última cor registrada
    vector<bool> coberto(n, false);    // há uma placa sobre o quadrado?
    vector<int> descoberto_em(n, -1);  // instante em que a placa saiu
    int ultima_pintura = -1;           // instante da última pintura
    char tinta = 'a';                  // cor usada nela

    // Se houve pintura desde que x ficou descoberto, ela vale para x.
    auto atualiza = [&](int x) {
        if (ultima_pintura > descoberto_em[x]) cor[x] = tinta;
    };

    for (int i = 0; i < q; i++) {
        int tipo;
        cin >> tipo;
        if (tipo == 1) {
            int x;
            cin >> x;
            x--;
            if (coberto[x]) descoberto_em[x] = i;
            else atualiza(x);  // a cor fica congelada sob a placa
            coberto[x] = !coberto[x];
        } else {
            cin >> tinta;
            ultima_pintura = i;
        }
    }
    for (int x = 0; x < n; x++)
        if (!coberto[x]) atualiza(x);
    cout << cor << '\n';
}
