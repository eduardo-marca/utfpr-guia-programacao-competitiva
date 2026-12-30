#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<string> s(n);
    for (auto& x : s) cin >> x;

    // Prioridade de escolha: a mais longa e, no empate, a maior.
    sort(s.begin(), s.end(), [](const string& a, const string& b) {
        return a.size() != b.size() ? a.size() > b.size() : a > b;
    });

    // Ordem de concatenação: a antes de b quando ab > ba.
    vector<int> ordem(n);
    iota(ordem.begin(), ordem.end(), 0);
    sort(ordem.begin(), ordem.end(), [&](int i, int j) {
        return s[i] + s[j] > s[j] + s[i];
    });

    // As k - 1 primeiras sempre entram. Falta escolher a última, r: para
    // cada par (tamanho, zeros à esquerda), basta testar a primeira.
    string melhor;
    set<pair<size_t, size_t>> vistos;
    for (int r = k - 1; r < n; r++) {
        size_t zeros = min(s[r].find_first_not_of('0'), s[r].size());
        if (!vistos.insert({s[r].size(), zeros}).second) continue;

        string atual;
        for (int i : ordem)
            if (i < k - 1 || i == r) atual += s[i];
        atual.erase(0, min(atual.find_first_not_of('0'), atual.size()));

        // Sem zeros à esquerda, o número com mais dígitos é o maior.
        if (atual.size() > melhor.size() ||
            (atual.size() == melhor.size() && atual > melhor))
            melhor = atual;
    }
    cout << (melhor.empty() ? "0" : melhor) << '\n';
}
