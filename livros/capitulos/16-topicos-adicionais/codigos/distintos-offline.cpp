#include "../../05-estruturas-de-dados/codigos/fenwick.cpp"
// Valores distintos em a[l..r] para muitas consultas, offline: ordena
// as consultas pelo fim r e, ao avançar r, mantém marcada (com 1 na
// Fenwick) só a ÚLTIMA ocorrência de cada valor já visto. A resposta
// de [l, r] é a soma das marcas em [l, r]. O((n + q) log n).
// q[i] = {l, r} (índices a partir de 0); devolve as respostas na ordem.
vi distintos_offline(const vi& a, const vector<pii>& q) {
    int n = sz(a);
    vi ordem(sz(q)), resp(sz(q));
    iota(all(ordem), 0);
    sort(all(ordem), [&](int x, int y) { return q[x].second < q[y].second; });
    Fenwick fw(n);
    map<int, int> ultima;                 // valor -> última posição
    int r = -1;
    for (int i : ordem) {
        while (r < q[i].second) {
            r++;
            auto it = ultima.find(a[r]);
            if (it != ultima.end()) fw.add(it->second, -1);  // desmarca
            ultima[a[r]] = r, fw.add(r, 1);
        }
        resp[i] = fw.soma(q[i].first, q[i].second);
    }
    return resp;
}
