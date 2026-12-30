// Código de Gray: ordem dos 2^n números de n bits em que vizinhos (e o
// último com o primeiro) diferem em um único bit.
ll gray(ll i) { return i ^ (i >> 1); }     // i-ésimo da ordem, i >= 0

// Inversa: posição de g na ordem. O(log g).
ll gray_inverso(ll g) {
    ll i = 0;
    for (; g; g >>= 1) i ^= g;
    return i;
}

// Visita os subconjuntos de {0, ..., n-1} trocando um elemento por vez:
// começa no conjunto vazio e chama troca(e) quando e entra ou sai. São
// 2^n - 1 chamadas; o elemento da i-ésima é o bit 1 mais baixo de i.
template <class F>
void subconjuntos_por_trocas(int n, F troca) {
    for (int i = 1; i < (1 << n); i++) troca(__builtin_ctz(i));
}
