#include <bits/stdc++.h>
using namespace std;

// Resumo de um trecho: CORINGA se só há -1, CONFLITO se há dois valores
// diferentes; senão, o único valor positivo que aparece.
const int CORINGA = -1, CONFLITO = 0;

int junta(int a, int b) {
    if (a == CORINGA) return b;
    if (b == CORINGA) return a;
    return a == b ? a : CONFLITO;  // CONFLITO com qualquer valor dá 0
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    // Segment tree iterativa: folhas em n..2n - 1, pai de i em i / 2.
    vector<int> arv(2 * n, CORINGA);
    for (int i = 0; i < n; i++) cin >> arv[n + i];
    for (int i = n - 1; i >= 1; i--)
        arv[i] = junta(arv[2 * i], arv[2 * i + 1]);

    while (q--) {
        int tipo, a, b;
        cin >> tipo >> a >> b;
        if (tipo == 1) {
            int i = n + a - 1;
            arv[i] = b;
            for (i /= 2; i >= 1; i /= 2)
                arv[i] = junta(arv[2 * i], arv[2 * i + 1]);
        } else {
            int resumo = CORINGA;
            // Intervalo semiaberto [l, r) nas folhas.
            for (int l = n + a - 1, r = n + b; l < r; l /= 2, r /= 2) {
                if (l & 1) resumo = junta(resumo, arv[l++]);
                if (r & 1) resumo = junta(resumo, arv[--r]);
            }
            cout << (resumo != CONFLITO ? "Yes\n" : "No\n");
        }
    }
}
