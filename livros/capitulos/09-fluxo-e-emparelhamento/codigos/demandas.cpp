#include "dinic.cpp"
// Fluxo com demandas (limites inferiores): a aresta u->v deve levar entre
// lo e hi unidades. Vértices 0..n-1. Chame UMA das funções:
//   circulacao(): existe circulação viável (conservação em todos)?
//   fluxo(s, t, maximo): maior (ou menor, com maximo = false) fluxo s->t
//     viável; -1 se não houver nenhum. Supõe que nenhuma aresta entra
//     em s ou sai de t (o fluxo é >= 0).
// Depois, fluxo_em(i) dá o fluxo da i-ésima aresta. Custo: um Dinic.
struct FluxoDemandas {
    int n;
    Dinic d;
    vll exc, lo;                        // exc[v]: entra lo - sai lo
    vi ids;
    FluxoDemandas(int n) : n(n), d(n + 2), exc(n, 0) {}
    int add(int u, int v, ll l, ll h) {
        exc[v] += l, exc[u] -= l, lo.push_back(l);
        ids.push_back(d.add(u, v, h - l));
        return sz(ids) - 1;
    }
    bool viavel() {                     // fonte n e sorvedouro n + 1
        ll precisa = 0;
        for (int v = 0; v < n; v++)
            if (exc[v] > 0) d.add(n, v, exc[v]), precisa += exc[v];
            else if (exc[v] < 0) d.add(v, n + 1, -exc[v]);
        return d.maxflow(n, n + 1) == precisa;
    }
    bool circulacao() { return viavel(); }
    ll fluxo(int s, int t, bool maximo = true) {
        int id = d.add(t, s, LLONG_MAX / 4);  // devolve o fluxo de t a s
        if (!viavel()) return -1;
        ll f = d.fluxo_em(id);
        d.e[id].cap = d.e[id ^ 1].cap = 0;    // remove a aresta t->s
        return maximo ? f + d.maxflow(s, t) : f - d.maxflow(t, s);
    }
    ll fluxo_em(int i) { return lo[i] + d.fluxo_em(ids[i]); }
};
