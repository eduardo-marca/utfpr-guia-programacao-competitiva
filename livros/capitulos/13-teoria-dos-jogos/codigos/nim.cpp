// Nim: o jogador da vez vence se e somente se o XOR das pilhas != 0.
// jogada_nim devolve uma jogada vencedora {pilha, nova quantidade},
// ou {-1, -1} se a posição é perdedora. O(n).
bool vence_nim(const vll& a) {
    ll x = 0;
    for (ll v : a) x ^= v;
    return x != 0;
}

pair<int, ll> jogada_nim(const vll& a) {
    ll x = 0;
    for (ll v : a) x ^= v;
    if (x == 0) return {-1, -1};
    for (int i = 0; i < sz(a); i++)
        if ((a[i] ^ x) < a[i]) return {i, a[i] ^ x};  // deixa o XOR em 0
    return {-1, -1};                                    // nunca acontece
}
