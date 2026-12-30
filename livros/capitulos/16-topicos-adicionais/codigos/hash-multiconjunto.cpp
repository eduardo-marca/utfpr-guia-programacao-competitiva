// Hashing aleatório de multiconjuntos: cada valor recebe um número
// aleatório de 64 bits e um multiconjunto vale a SOMA (mod 2^64) dos
// números de seus elementos. Multiconjuntos iguais têm hashes iguais;
// diferentes colidem com probabilidade ~2^-64 por comparação.
// HashMulti(a): hash de a[l..r] em O(1), após pré-cálculo O(n log n).
// Requer aleatorio.cpp (rng).
#include "aleatorio.cpp"

struct HashMulti {
    map<ll, ull> h;                             // valor -> número aleatório
    vector<ull> pre;
    ull de(ll v) {
        auto it = h.find(v);
        if (it == h.end()) it = h.emplace(v, rng()).first;
        return it->second;
    }
    HashMulti(const vll& a) : pre(sz(a) + 1, 0) {
        for (int i = 0; i < sz(a); i++) pre[i + 1] = pre[i] + de(a[i]);
    }
    ull get(int l, int r) { return pre[r + 1] - pre[l]; }   // a[l..r]
};
