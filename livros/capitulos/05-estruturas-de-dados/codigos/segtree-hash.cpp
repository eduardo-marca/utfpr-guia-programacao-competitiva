// Nó para a SegIt (segtree-iterativa.cpp): hash de s[l..r) com troca de
// caracteres. Guarda o hash nos dois sentidos: s[l..r) é palíndromo se
// h == hr. Usa MODH, mulmod e base_aleatoria do hash do Cap. 14.
#include "../../14-strings/codigos/hashing.cpp"
const ull BASEH = base_aleatoria();
struct NoHash { ull h = 0, hr = 0, pot = 1; };     // pot = BASEH^tamanho
NoHash folha_hash(char c) { return {(ull)c, (ull)c, BASEH}; }
NoHash junta(const NoHash& a, const NoHash& b) {
    return {(mulmod(a.h, b.pot) + b.h) % MODH,    // a seguido de b
            (mulmod(b.hr, a.pot) + a.hr) % MODH,  // b ao contrário, depois a
            mulmod(a.pot, b.pot)};
}
