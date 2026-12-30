#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    const int NIVEIS = 18;  // 2^18 > 2 * 10^5
    vector<vector<int>> salto(NIVEIS, vector<int>(n + 1));
    vector<int>& t = salto[0];
    vector<int> chegam(n + 1, 0);
    for (int v = 1; v <= n; v++) {
        cin >> t[v];
        chegam[t[v]]++;
    }
    for (int j = 1; j < NIVEIS; j++)
        for (int v = 1; v <= n; v++)
            salto[j][v] = salto[j - 1][salto[j - 1][v]];
    auto pula = [&](int v, int k) {
        for (int j = 0; j < NIVEIS; j++)
            if (k >> j & 1) v = salto[j][v];
        return v;
    };

    // Retira, um a um, os planetas aonde ninguém mais chega.
    // Os que sobram formam os ciclos.
    vector<int> fora;
    for (int v = 1; v <= n; v++)
        if (chegam[v] == 0) fora.push_back(v);
    for (int i = 0; i < (int)fora.size(); i++) {
        int u = t[fora[i]];
        if (--chegam[u] == 0) fora.push_back(u);
    }

    // ciclo[v]: número do ciclo; pos[v]: posição nele; prof[v]: passos de v
    // até entrar em um ciclo (0 para quem está em um).
    vector<int> ciclo(n + 1, -1), pos(n + 1, 0), prof(n + 1, 0), tamanho;
    for (int v = 1; v <= n; v++) {
        if (chegam[v] == 0 || ciclo[v] != -1) continue;
        int k = 0;
        for (int u = v; ciclo[u] == -1; u = t[u]) {
            ciclo[u] = tamanho.size();
            pos[u] = k++;
        }
        tamanho.push_back(k);
    }
    for (int i = (int)fora.size() - 1; i >= 0; i--)
        prof[fora[i]] = prof[t[fora[i]]] + 1;

    while (q--) {
        int a, b;
        cin >> a >> b;
        int resposta = -1;
        if (ciclo[b] == -1) {  // b fica fora dos ciclos
            int k = prof[a] - prof[b];
            if (k >= 0 && pula(a, k) == b) resposta = k;
        } else {
            int e = pula(a, prof[a]);  // por onde a entra no ciclo
            if (ciclo[e] == ciclo[b]) {
                int volta = tamanho[ciclo[b]];
                resposta = prof[a] + (pos[b] - pos[e] + volta) % volta;
            }
        }
        cout << resposta << '\n';
    }
}
