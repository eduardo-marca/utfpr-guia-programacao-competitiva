// Nó e marca para a SegGen (segtree-generica.cpp): aplicar x -> b x + c
// em a[l..r] e consultar a soma de a[l..r], módulo 998244353.
// SegGen<NoAfim, MarcaAfim> s(folhas);  s.atualiza(l, r, {b, c});
// s.consulta(l, r).soma.  Folha: NoAfim{a[i] % MODA}.
const ll MODA = 998244353;
struct NoAfim { ll soma = 0; };
struct MarcaAfim { ll b = 1, c = 0; };            // identidade: x -> x
NoAfim junta(const NoAfim& x, const NoAfim& y) {
    return {(x.soma + y.soma) % MODA};
}
void aplica(NoAfim& x, const MarcaAfim& m, int len) {
    x.soma = (m.b * x.soma + m.c * len) % MODA;   // soma(b a_i + c)
}
MarcaAfim compoe(const MarcaAfim& nova, const MarcaAfim& velha) {
    // nova(velha(x)) = nb (vb x + vc) + nc
    return {nova.b * velha.b % MODA, (nova.b * velha.c + nova.c) % MODA};
}
