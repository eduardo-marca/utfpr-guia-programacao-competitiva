// Nó e marca para a SegGen (segtree-generica.cpp): somar v em a[l..r] e
// consultar o mínimo de a[l..r] e quantas vezes ele aparece. Se o mínimo
// é 0, cnt conta as posições com valor 0 (ex.: posições não cobertas).
// Folha: NoMin{a[i], 1}.  s.atualiza(l, r, {v});  s.consulta(l, r).
struct NoMin { ll mn = LLONG_MAX; int cnt = 0; };   // neutro: mínimo "infinito"
struct MarcaSoma { ll v = 0; };
NoMin junta(const NoMin& a, const NoMin& b) {
    if (a.mn != b.mn) return a.mn < b.mn ? a : b;
    return {a.mn, a.cnt + b.cnt};
}
void aplica(NoMin& x, const MarcaSoma& m, int) { x.mn += m.v; }
MarcaSoma compoe(const MarcaSoma& nova, const MarcaSoma& velha) {
    return {nova.v + velha.v};
}
