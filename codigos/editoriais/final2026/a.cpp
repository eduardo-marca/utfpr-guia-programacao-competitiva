#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;
#define all(x) (x).begin(), (x).end()

// Final 2026 A (Antonia's Ants): duas cores bastam, no padrão 1 1 2 2, em
// que os dois vizinhos de um doce têm cores diferentes. A partir do início,
// o caminho é único. Interativo. O(N + soma dos M).
int main() {
    int n;
    cin >> n;
    // Onde o padrão começa: com n par, o meio da fila tem de cair entre duas
    // duplas, para ela não ser igual ao próprio reverso.
    int ini = n % 2 == 0 ? n / 2 % 2 : 0;
    auto cor = [&](int p) { return ((p % 4 + 4) % 4) / 2 + 1; };
    cout << 2;
    for (int i = 0; i < n; i++) cout << " " << cor(ini + i);
    cout << endl;
    int q;
    cin >> q;
    while (q--) {
        int m;
        cin >> m;
        vi s(m), p(m);
        for (int& x : s) cin >> x;
        // Testa os quatro inícios possíveis no padrão infinito.
        for (int c = 0; c < 4; c++) {
            if (cor(c) != s[0]) continue;
            p[0] = c;
            for (int i = 1; i < m; i++)
                p[i] = p[i - 1] + (cor(p[i - 1] + 1) == s[i] ? 1 : -1);
            auto [a, b] = minmax_element(all(p));
            int esq = *a;
            // O trecho visitado é a fila inteira: tamanho n e mesma fase.
            if (*b - esq + 1 != n || ((esq - ini) % 4 + 4) % 4) continue;
            for (int i = 0; i < m; i++)
                cout << p[i] - esq + 1 << (i + 1 < m ? " " : "");
            cout << endl;
            break;
        }
    }
}
