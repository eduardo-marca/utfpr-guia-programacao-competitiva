#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
#define sz(x) (int)(x).size()

// Final 2025 A (Apple Pie): a sequência é uma trilha que usa cada aresta do
// grafo completo uma vez. Verifica se o que falta ainda forma uma trilha
// entre as duas partes. O(N^2 + P + Q).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<bool>> usada(n, vector<bool>(n, false));
    vi grau(n, n - 1);                             // arestas que faltam
    ll faltam = (ll)n * (n - 1) / 2;
    bool ok = true;
    int a = -1, b = -1;                            // fim da 1a, início da 2a
    for (int parte = 0; parte < 2; parte++) {
        int p, ant = -1;
        cin >> p;
        while (p--) {
            int x;
            cin >> x;
            x--;
            if (ant == -1) {
                if (parte) b = x;
            } else if (x == ant || usada[x][ant]) {
                ok = false;
            } else {
                usada[x][ant] = usada[ant][x] = true;
                grau[x]--, grau[ant]--, faltam--;
            }
            ant = x;
        }
        if (!parte) a = ant;
    }
    if (a != -1 && b != -1 && !faltam) ok = false; // a e b são vizinhos
    int impares = 0;
    for (int v = 0; v < n; v++) impares += grau[v] % 2;
    if (a != -1 && b != -1) {                      // trilha de a até b
        if (a == b) ok = ok && impares == 0;
        else ok = ok && impares == 2 && grau[a] % 2 && grau[b] % 2;
    } else {                                       // no máximo uma ponta fixa
        int x = max(a, b);
        ok = ok && impares <= 2;
        if (impares && x != -1) ok = ok && grau[x] % 2;
    }
    if (ok && faltam) {                            // o que falta é conexo?
        int s = max(a, b);
        if (s == -1) s = 0;
        vector<bool> visto(n, false);
        vi fila = {s};
        visto[s] = true;
        for (int i = 0; i < sz(fila); i++)
            for (int u = 0; u < n; u++)
                if (u != fila[i] && !visto[u] && !usada[fila[i]][u])
                    visto[u] = true, fila.push_back(u);
        for (int v = 0; v < n; v++) ok = ok && (visto[v] || !grau[v]);
    }
    cout << (ok ? 'Y' : 'N') << '\n';
}
