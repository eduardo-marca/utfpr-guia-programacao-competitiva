#include <bits/stdc++.h>
using namespace std;

// Mantém a soma dos l maiores valores de um conjunto que muda.
struct Maiores {
    size_t l;
    long long soma = 0;             // soma dos valores em melhores
    multiset<int> melhores, resto;  // melhores tem até l valores

    void insere(int x) {
        melhores.insert(x);
        soma += x;
        if (melhores.size() > l) {  // sobrou um: o menor desce
            auto it = melhores.begin();
            soma -= *it;
            resto.insert(*it);
            melhores.erase(it);
        }
    }

    void remove(int x) {
        auto it = resto.find(x);
        if (it != resto.end()) {
            resto.erase(it);
            return;
        }
        melhores.erase(melhores.find(x));
        soma -= x;
        if (!resto.empty()) {  // abriu uma vaga: o maior do resto sobe
            auto maior = prev(resto.end());
            soma += *maior;
            melhores.insert(*maior);
            resto.erase(maior);
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    size_t l;
    cin >> n;
    vector<int> a(n), b(n);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;
    cin >> k >> l;

    // Começa com as k cartas da esquerda.
    Maiores tras{l, 0, {}, {}};
    long long frente = 0;
    for (int i = 0; i < k; i++) {
        frente += a[i];
        tras.insere(b[i]);
    }
    long long melhor = frente + tras.soma;
    // Troca, uma por vez, a última da esquerda por mais uma da direita.
    for (int i = 1; i <= k; i++) {
        int sai = k - i, entra = n - i;
        frente += a[entra] - a[sai];
        tras.remove(b[sai]);
        tras.insere(b[entra]);
        melhor = max(melhor, frente + tras.soma);
    }
    cout << melhor << '\n';
}
