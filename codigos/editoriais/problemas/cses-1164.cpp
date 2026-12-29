#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<array<int, 3>> clientes(n);  // {chegada, saída, índice}
    for (int i = 0; i < n; i++) {
        cin >> clientes[i][0] >> clientes[i][1];
        clientes[i][2] = i;
    }
    sort(clientes.begin(), clientes.end());

    // Quartos já abertos: (dia em que fica livre, número).
    // O que fica livre primeiro está no topo.
    priority_queue<pair<int, int>, vector<pair<int, int>>,
                   greater<pair<int, int>>> quartos;
    vector<int> resposta(n);
    for (auto [chegada, saida, i] : clientes) {
        int quarto;
        if (!quartos.empty() && quartos.top().first < chegada) {
            quarto = quartos.top().second;  // já está vazio
            quartos.pop();
        } else {
            quarto = quartos.size() + 1;  // todos ocupados: abre outro
        }
        resposta[i] = quarto;
        quartos.push({saida, quarto});
    }

    cout << quartos.size() << '\n';
    for (int q : resposta) cout << q << ' ';
    cout << '\n';
}
