#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Pessoas de uma cor, em ordem. Se o bloco da cor começa em p, o custo é a
// soma de |a[j] - p|, com a[j] = x[j] - j.
struct Cor {
    vector<ll> a, pre;  // a em ordem crescente e as suas somas de prefixo

    int tam() const { return a.size(); }
    int ate(ll p) const {  // quantos a[j] <= p
        return upper_bound(a.begin(), a.end(), p) - a.begin();
    }
    ll custo(ll p) const {
        ll q = ate(p);
        return (p * q - pre[q]) + (pre.back() - pre[q] - p * (tam() - q));
    }
};

// Um grupo: cores encostadas, numa certa ordem. Os grupos formam uma trie:
// filho[c] é o mesmo grupo com a cor c acrescentada à direita.
struct Grupo {
    ll inicio = 0, custo = 0;  // melhor início (o menor deles) e seu custo
    int tam = 0;
    array<int, 8> filho{};
};

struct Solucao {
    vector<Cor> cores;
    vector<Grupo> grupos;
    vector<pair<int, int>> atual;  // (cor, deslocamento) do grupo em montagem
    ll melhor = LLONG_MAX;

    // Cria todos os grupos que estendem o grupo g.
    void monta(int g, int usadas) {
        for (int c = 0; c < (int)cores.size(); c++) {
            if (usadas >> c & 1) continue;
            int desl = grupos[g].tam;
            atual.push_back({c, desl});
            Grupo novo;
            novo.tam = desl + cores[c].tam();

            // O melhor início é uma mediana, e está entre o melhor início
            // de g e o melhor início só para a cor c.
            ll so_c = cores[c].a[(cores[c].tam() - 1) / 2] - desl;
            ll lo = so_c, hi = so_c;
            if (g != 0) {
                lo = min(lo, grupos[g].inicio);
                hi = max(hi, grupos[g].inicio);
            }
            while (lo < hi) {
                ll p = lo + (hi - lo) / 2;
                int q = 0;
                for (auto [cor, d] : atual) q += cores[cor].ate(p + d);
                if (2 * q >= novo.tam) hi = p;
                else lo = p + 1;
            }
            novo.inicio = lo;
            for (auto [cor, d] : atual) novo.custo += cores[cor].custo(lo + d);

            int id = grupos.size();
            grupos.push_back(novo);
            grupos[g].filho[c] = id;
            monta(id, usadas | 1 << c);
            atual.pop_back();
        }
    }

    // g: grupo aberto. Os grupos anteriores terminam antes de "fim" e
    // custaram "custo".
    void combina(int g, int usadas, ll fim, ll custo) {
        const Grupo& gr = grupos[g];
        const int m = cores.size();
        // Opção 1: encostar mais uma cor no grupo aberto.
        for (int c = 0; c < m; c++)
            if (!(usadas >> c & 1))
                combina(gr.filho[c], usadas | 1 << c, fim, custo);

        // Opção 2: fechar o grupo, se ele couber à direita dos anteriores.
        if (g == 0 || gr.inicio < fim) return;
        custo += gr.custo;
        if (custo >= melhor) return;
        if (usadas == (1 << m) - 1) {
            melhor = custo;
            return;
        }
        for (int c = 0; c < m; c++)
            if (!(usadas >> c & 1))
                combina(grupos[0].filho[c], usadas | 1 << c,
                        gr.inicio + gr.tam, custo);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<ll>> x(8);
    for (int i = 0; i < n; i++) {
        ll xi;
        int c;
        cin >> xi >> c;
        x[c - 1].push_back(xi);
    }

    Solucao s;
    for (auto& v : x) {
        if (v.empty()) continue;  // cor que não aparece
        sort(v.begin(), v.end());
        Cor cor;
        cor.pre.push_back(0);
        for (int j = 0; j < (int)v.size(); j++) {
            cor.a.push_back(v[j] - j);
            cor.pre.push_back(cor.pre.back() + cor.a.back());
        }
        s.cores.push_back(cor);
    }

    s.grupos.push_back(Grupo());  // grupo 0: vazio
    s.monta(0, 0);
    s.combina(0, 0, LLONG_MIN, 0);
    cout << s.melhor << '\n';
}
