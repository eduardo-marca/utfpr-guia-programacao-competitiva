#include <bits/stdc++.h>
using namespace std;

// Em quantas posições a e b diferem, ou -1 se os tamanhos são diferentes.
int diferencas(const string& a, const string& b) {
    if (a.size() != b.size()) return -1;
    int total = 0;
    for (size_t i = 0; i < a.size(); i++) total += a[i] != b[i];
    return total;
}

int main() {
    int n, m;
    cin >> n >> m;
    vector<string> nome(n);
    for (string& s : nome) cin >> s;

    vector<int> votos(n, 0);
    while (m--) {
        string t;
        cin >> t;
        int igual = -1;           // candidato com o nome exato
        int perto = -1, qtd = 0;  // candidatos a uma troca de distância
        for (int i = 0; i < n; i++) {
            int d = diferencas(nome[i], t);
            if (d == 0) igual = i;
            if (d == 1) {
                perto = i;
                qtd++;
            }
        }
        if (igual != -1) votos[igual]++;  // o nome exato tem prioridade
        else if (qtd == 1) votos[perto]++;
    }
    for (int v : votos) cout << v << '\n';
}
