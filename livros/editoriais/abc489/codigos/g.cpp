#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

// Segment trees esparsas sobre os números dos vértices, com merge. Cada nó
// com dois filhos é o dono do par (maior da esquerda, menor da direita),
// que são vizinhos na lista ordenada.
struct Arvores {
    struct No {
        int esq = 0, dir = 0;  // filhos (0 = vazio)
        int qtd = 0;           // quantos vértices há no intervalo
        int menor = 0, maior = 0;
        int lca = 0;           // LCA do par deste nó
        long long tag = 0;     // soma de v_i * 2^(vértices à esquerda do nó)
    };
    vector<No> no;
    vector<long long> pot, u;  // potências de 2 e a resposta

    Arvores(int n) : no(1), pot(n + 1, 1), u(n + 1) {
        for (int i = 1; i <= n; i++) pot[i] = 2 * pot[i - 1] % MOD;
    }

    // Árvore que contém só o vértice x, no intervalo [l, r].
    int cria(int l, int r, int x) {
        int a = no.size();
        no.push_back({});
        no[a].qtd = 1;
        no[a].menor = no[a].maior = x;
        if (l < r) {
            int m = (l + r) / 2;
            int f = x <= m ? cria(l, m, x) : cria(m + 1, r, x);
            (x <= m ? no[a].esq : no[a].dir) = f;
        }
        return a;
    }

    // Paga o par deste nó e passa a tag aos filhos.
    void desce(int a) {
        long long t = no[a].tag;
        no[a].tag = 0;
        int e = no[a].esq, d = no[a].dir;
        long long td = t * pot[no[e].qtd] % MOD;  // no[0].qtd = 0
        if (e && d) u[no[a].lca] = (u[no[a].lca] + td) % MOD;
        if (e) no[e].tag = (no[e].tag + t) % MOD;
        if (d) no[d].tag = (no[d].tag + td) % MOD;
    }

    // Par deste nó. Se falta um filho, há um 0 no lugar.
    pair<int, int> par(int a) {
        return {no[no[a].esq].maior, no[no[a].dir].menor};
    }

    // Junta b em a. Os pares que surgem agora têm LCA igual a x.
    int junta(int a, int b, int x) {
        if (!a || !b) return a + b;
        desce(a);  // antes de mudar a estrutura, acerta as contas
        desce(b);
        auto par_a = par(a), par_b = par(b);
        int e = junta(no[a].esq, no[b].esq, x);
        int d = junta(no[a].dir, no[b].dir, x);
        no[a].esq = e;
        no[a].dir = d;
        no[a].qtd = no[e].qtd + no[d].qtd;
        no[a].menor = no[e ? e : d].menor;
        no[a].maior = no[d ? d : e].maior;
        if (par(a) == par_a) return a;  // o par de a continua: mesmo LCA
        no[a].lca = par(a) == par_b ? no[b].lca : x;
        return a;
    }

    void desce_tudo(int a) {
        if (!a) return;
        desce(a);
        desce_tudo(no[a].esq);
        desce_tudo(no[a].dir);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> pai(n + 1);
    vector<vector<int>> filhos(n + 1);
    for (int i = 2; i <= n; i++) {
        cin >> pai[i];
        filhos[pai[i]].push_back(i);
    }
    vector<long long> v(n + 1);
    for (int i = 1; i <= n; i++) cin >> v[i];

    // Ordem de BFS: de trás para frente, os filhos vêm antes do pai.
    vector<int> ordem{1};
    for (int i = 0; i < (int)ordem.size(); i++)
        for (int f : filhos[ordem[i]]) ordem.push_back(f);

    Arvores arv(n);
    vector<int> raiz(n + 1);
    for (int i = 1; i <= n; i++) raiz[i] = arv.cria(1, n, i);

    for (int k = n - 1; k >= 0; k--) {
        int i = ordem[k];  // a árvore de i já tem todos os descendentes
        long long& tag = arv.no[raiz[i]].tag;
        tag = (tag + v[i]) % MOD;
        if (i != 1) raiz[pai[i]] = arv.junta(raiz[pai[i]], raiz[i], pai[i]);
    }
    arv.desce_tudo(raiz[1]);

    for (int i = 1; i <= n; i++) cout << arv.u[i] << '\n';
}
