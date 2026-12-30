// Mo com atualizações: consultas de distintos em a[l..r] intercaladas com
// atribuições a[p] = x. O tempo (quantas atualizações já valem) é a 3ª
// coordenada. Blocos de tamanho ~ n^(2/3): O(n^(5/3)) passos.
// ops[i] = {tipo, x, y}: tipo 0 consulta [x, y]; tipo 1 faz a[x] = y.
// Valores em [0, V). Devolve as respostas das consultas, em ordem.
vi mo_atualizacoes(vi a, const vector<array<int, 3>>& ops, int V) {
    struct Q { int l, r, t, id; };
    vector<Q> qs;
    vector<array<int, 3>> upd;                     // {pos, valor antigo, novo}
    vi cur = a;
    for (auto [tipo, x, y] : ops) {
        if (tipo == 0) qs.push_back({x, y, sz(upd), sz(qs)});
        else upd.push_back({x, cur[x], y}), cur[x] = y;
    }
    int n = sz(a), B = max(1, (int)cbrt((double)n * n));
    sort(all(qs), [&](const Q& p, const Q& q) {
        if (p.l / B != q.l / B) return p.l / B < q.l / B;
        if (p.r / B != q.r / B) return p.r / B < q.r / B;
        return p.t < q.t;
    });
    vi cnt(V, 0), res(sz(qs));
    int distintos = 0, L = 0, R = -1, T = 0;       // T atualizações aplicadas
    auto add = [&](int v) { if (cnt[v]++ == 0) distintos++; };
    auto rem = [&](int v) { if (--cnt[v] == 0) distintos--; };
    auto troca = [&](int pos, int v) {             // a[pos] = v, mantendo cnt
        if (L <= pos && pos <= R) rem(a[pos]), add(v);
        a[pos] = v;
    };
    for (auto& q : qs) {
        while (T < q.t) troca(upd[T][0], upd[T][2]), T++;
        while (T > q.t) T--, troca(upd[T][0], upd[T][1]);
        while (R < q.r) add(a[++R]);
        while (L > q.l) add(a[--L]);
        while (R > q.r) rem(a[R--]);
        while (L < q.l) rem(a[L++]);
        res[q.id] = distintos;
    }
    return res;
}
