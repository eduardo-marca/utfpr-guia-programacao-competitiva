#include <bits/stdc++.h>
using namespace std;

// Fenwick tree: soma em uma posição e soma das i primeiras posições.
struct Fenwick {
    vector<int> t;
    Fenwick(int n) : t(n + 1, 0) {}
    void soma(int i) {  // acrescenta 1 na posição i (a partir de 0)
        for (i++; i < (int)t.size(); i += i & -i) t[i]++;
    }
    int prefixo(int i) {  // total das posições 0, ..., i - 1
        int total = 0;
        for (; i > 0; i -= i & -i) total += t[i];
        return total;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long L, R;
    cin >> n >> L >> R;
    vector<long long> p(n + 1, 0);  // p[i]: soma dos i primeiros
    for (int i = 1; i <= n; i++) {
        cin >> p[i];
        p[i] += p[i - 1];
    }

    // A árvore conta os prefixos já vistos, pela posição na lista ordenada.
    vector<long long> ord = p;
    sort(ord.begin(), ord.end());
    ord.erase(unique(ord.begin(), ord.end()), ord.end());
    auto menores = [&](long long v) {  // quantos valores de ord são < v
        return int(lower_bound(ord.begin(), ord.end(), v) - ord.begin());
    };

    Fenwick vistos(ord.size());
    vistos.soma(menores(p[0]));
    long long resposta = 0;
    for (int j = 1; j <= n; j++) {
        // Prefixos anteriores com valor entre p[j] - R e p[j] - L.
        resposta += vistos.prefixo(menores(p[j] - L + 1)) -
                    vistos.prefixo(menores(p[j] - R));
        vistos.soma(menores(p[j]));
    }
    cout << resposta << '\n';
}
