#include <bits/stdc++.h>
using namespace std;

// Guarda os k menores em "dentro" e o resto em "fora".
struct Menores {
    size_t k;
    long long soma = 0;  // soma de "dentro"
    multiset<int> dentro, fora;

    void insere(int x) {
        dentro.insert(x);
        soma += x;
        if (dentro.size() > k) {  // passou de k: o maior vai para fora
            auto maior = prev(dentro.end());
            soma -= *maior;
            fora.insert(*maior);
            dentro.erase(maior);
        }
    }

    void remove(int x) {
        auto it = dentro.find(x);
        if (it == dentro.end()) {
            fora.erase(fora.find(x));
            return;
        }
        soma -= x;
        dentro.erase(it);
        if (!fora.empty()) {  // abriu uma vaga: entra o menor de fora
            auto menor = fora.begin();
            soma += *menor;
            dentro.insert(*menor);
            fora.erase(menor);
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    Menores janela;
    janela.k = k;
    for (int i = 0; i < n; i++) {
        if (i >= m) janela.remove(a[i - m]);
        janela.insere(a[i]);
        if (i >= m - 1) cout << janela.soma << ' ';
    }
    cout << '\n';
}
