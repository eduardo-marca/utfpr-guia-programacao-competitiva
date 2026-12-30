#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;

// Final 2026 E (Escape Plan): dos filhos para os pais, cada nó recebe o
// túnel de um poço da subárvore, desde que sobre outro para subir. Listas
// encadeadas guardam os poços ainda sem túnel. O(N).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vi pai(n + 1, 0), e(n + 1, 0);
    // Lista de v: ini[v], prox[ini[v]], ..., fim[v] (0 = vazia).
    vi ini(n + 1, 0), fim(n + 1, 0), prox(n + 1, 0);
    for (int i = 2; i <= n; i++) cin >> pai[i];
    for (int v = n; v >= 1; v--) {
        if (!ini[v]) {
            ini[v] = fim[v] = v;                 // folha: um poço
        } else if (v == 1 || ini[v] != fim[v]) { // na raiz, usa o último
            e[ini[v]] = v;
            ini[v] = prox[ini[v]];
        }
        int p = pai[v];
        if (!p) continue;
        if (ini[p]) prox[fim[v]] = ini[p];       // junta na lista do pai
        else fim[p] = fim[v];
        ini[p] = ini[v];
    }
    if (ini[1]) {                                // sobrou poço sem túnel
        cout << "*\n";
    } else {
        for (int i = 1; i <= n; i++) cout << e[i] << " \n"[i == n];
    }
}
