// CSES 2129 (Task Assignment): n funcionários, n tarefas e o custo de
// cada par; cada funcionário faz uma tarefa diferente com custo total
// mínimo. Algoritmo húngaro. O(n^3).
// Cole aqui o húngaro da apostila (hungaro.cpp):
#include "capitulos/09-fluxo-e-emparelhamento/codigos/hungaro.cpp"

int main() {
    int n;
    cin >> n;
    vector<vll> a(n, vll(n));
    for (auto& l : a)
        for (ll& x : l) cin >> x;
    auto [custo, tarefa] = hungaro(a);
    cout << custo << '\n';
    for (int i = 0; i < n; i++) cout << i + 1 << ' ' << tarefa[i] + 1 << '\n';
}
