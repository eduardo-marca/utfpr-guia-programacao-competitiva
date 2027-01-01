#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    map<string, int> numero;  // cada trecho de 3 letras vira um vértice
    auto vertice = [&](const string& t) {
        return numero.insert({t, (int)numero.size()}).first->second;
    };
    vector<int> de(n), para(n);
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        de[i] = vertice(s.substr(0, 3));
        para[i] = vertice(s.substr(s.size() - 3));
    }
    int v = numero.size();
    vector<vector<int>> chegam(v);  // arestas ao contrário
    vector<int> saidas(v);
    for (int i = 0; i < n; i++) {
        chegam[para[i]].push_back(de[i]);
        saidas[de[i]]++;
    }

    // Resultado de quem joga a partir do vértice: 1 vence, -1 perde.
    vector<int> res(v);
    queue<int> fila;
    for (int u = 0; u < v; u++) {
        if (saidas[u] == 0) {
            res[u] = -1;
            fila.push(u);
        }
    }
    while (!fila.empty()) {
        int u = fila.front();
        fila.pop();
        for (int w : chegam[u]) {
            if (res[w] != 0) continue;
            if (res[u] == -1) {
                res[w] = 1;  // deixa o outro em posição perdedora
                fila.push(w);
            } else if (--saidas[w] == 0) {
                res[w] = -1;  // todas as jogadas levam o outro a vencer
                fila.push(w);
            }
        }
    }
    for (int i = 0; i < n; i++) {
        int r = res[para[i]];  // agora é a vez de Aoki
        if (r == -1) cout << "Takahashi\n";
        else if (r == 1) cout << "Aoki\n";
        else cout << "Draw\n";
    }
}
