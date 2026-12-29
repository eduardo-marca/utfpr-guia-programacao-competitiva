#include <bits/stdc++.h>
using namespace std;

struct No {
    long long valor, soma;
    int tam = 1, esq = 0, dir = 0;
    unsigned prio;
    bool vira = false;  // falta inverter os filhos
};
vector<No> t(1);  // t[0] é a árvore vazia
mt19937 sorteio(712367);

void empurra(int x) {
    if (!t[x].vira) return;
    swap(t[x].esq, t[x].dir);
    if (t[x].esq) t[t[x].esq].vira ^= true;
    if (t[x].dir) t[t[x].dir].vira ^= true;
    t[x].vira = false;
}

void atualiza(int x) {
    int e = t[x].esq, d = t[x].dir;
    t[x].tam = t[e].tam + 1 + t[d].tam;
    t[x].soma = t[e].soma + t[x].valor + t[d].soma;
}

// a recebe os k primeiros elementos de x; b, os outros
void separa(int x, int k, int& a, int& b) {
    if (x == 0) {
        a = b = 0;
        return;
    }
    empurra(x);
    int e = t[x].esq, d = t[x].dir;
    if (t[e].tam >= k) {
        separa(e, k, a, e);
        t[x].esq = e;
        b = x;
    } else {
        separa(d, k - t[e].tam - 1, d, b);
        t[x].dir = d;
        a = x;
    }
    atualiza(x);
}

int junta(int a, int b) {  // tudo de a antes de tudo de b
    if (a == 0 || b == 0) return a + b;
    if (t[a].prio > t[b].prio) {
        empurra(a);
        int d = junta(t[a].dir, b);
        t[a].dir = d;
        atualiza(a);
        return a;
    }
    empurra(b);
    int e = junta(a, t[b].esq);
    t[b].esq = e;
    atualiza(b);
    return b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    t[0].tam = 0;
    t[0].valor = t[0].soma = 0;
    int n, m, raiz = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        No novo;
        cin >> novo.valor;
        novo.soma = novo.valor;
        novo.prio = sorteio();
        t.push_back(novo);
        raiz = junta(raiz, i);
    }
    while (m--) {
        int tipo, a, b;
        cin >> tipo >> a >> b;
        int antes, meio, depois;
        separa(raiz, b, meio, depois);
        separa(meio, a - 1, antes, meio);
        if (tipo == 1) t[meio].vira ^= true;
        else cout << t[meio].soma << '\n';
        raiz = junta(junta(antes, meio), depois);
    }
}
