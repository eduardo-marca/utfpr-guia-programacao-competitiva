#include "segmentos.cpp"
// Interseção de semiplanos em O(n log n). Semiplano(a, b) é a região à
// ESQUERDA da reta orientada a -> b (com a borda). Devolve os vértices
// do polígono convexo da interseção, em ordem anti-horária, ou {} se
// ela for vazia ou degenerada (área zero: um ponto ou um segmento).
// A região precisa ser limitada: inclua sempre as quatro bordas de uma
// caixa grande que contenha a resposta.
struct Semiplano {
    Pt<ld> p, d;
    ld ang;
    Semiplano(Pt<ld> a, Pt<ld> b) : p(a), d(b - a), ang(atan2l(d.y, d.x)) {}
    // q fora do semiplano ou na borda (vértices na borda são descartados)
    bool fora(Pt<ld> q) const { return cross(d, q - p) < EPS; }
};
Pt<ld> inter(const Semiplano& s, const Semiplano& t) {
    return inter_retas(s.p, s.p + s.d, t.p, t.p + t.d);
}
vector<Pt<ld>> semiplanos(vector<Semiplano> h) {
    sort(all(h), [](const Semiplano& a, const Semiplano& b) {
        return a.ang < b.ang;
    });
    vector<Semiplano> u;                  // mesma direção: o mais restrito
    for (auto& s : h)
        if (!u.empty() && fabsl(s.ang - u.back().ang) < EPS) {
            if (s.fora(u.back().p)) u.back() = s;
        } else u.push_back(s);
    deque<Semiplano> dq;
    for (auto& s : u) {
        while (sz(dq) > 1 && s.fora(inter(dq[sz(dq) - 1], dq[sz(dq) - 2])))
            dq.pop_back();                // último vértice saiu de s
        while (sz(dq) > 1 && s.fora(inter(dq[0], dq[1]))) dq.pop_front();
        if (!dq.empty() && fabsl(cross(s.d, dq.back().d)) < EPS)
            return {};                    // opostos e vizinhos: vazio
        dq.push_back(s);
    }
    while (sz(dq) > 2 && dq[0].fora(inter(dq[sz(dq) - 1], dq[sz(dq) - 2])))
        dq.pop_back();                    // fecha o ciclo nas pontas
    while (sz(dq) > 2 && dq.back().fora(inter(dq[0], dq[1]))) dq.pop_front();
    if (sz(dq) < 3) return {};
    vector<Pt<ld>> r;
    for (int i = 0; i < sz(dq); i++)       // vértices: bordas vizinhas
        r.push_back(inter(dq[i], dq[(i + 1) % sz(dq)]));
    return r;
}
