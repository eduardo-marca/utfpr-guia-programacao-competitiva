// Nó para a SegIt (segtree-iterativa.cpp): maior soma de um subvetor de
// a[l..r), com atualização pontual (o subvetor vazio vale 0).
// SegIt<NoSub> s(n, NoSub(), [](NoSub a, NoSub b) { return junta(a, b); });
// s.t[n + i] = folha_sub(a[i]); s.build(); s.query(l, r).melhor
struct NoSub { ll soma = 0, pref = 0, suf = 0, melhor = 0; };
NoSub folha_sub(ll v) {
    ll p = max(v, 0LL);
    return {v, p, p, p};
}
NoSub junta(const NoSub& a, const NoSub& b) {
    return {a.soma + b.soma,
            max(a.pref, a.soma + b.pref),          // prefixo pode entrar em b
            max(b.suf, b.soma + a.suf),            // sufixo pode entrar em a
            max({a.melhor, b.melhor, a.suf + b.pref})};
}
