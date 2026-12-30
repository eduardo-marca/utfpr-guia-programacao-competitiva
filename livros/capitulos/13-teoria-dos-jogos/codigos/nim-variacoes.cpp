// Variações de Nim. Todas devolvem true se o jogador da vez vence. O(n).

// Misère Nim: quem tira o último objeto PERDE. Se todas as pilhas têm
// tamanho <= 1, vence quem tem um número par de pilhas não vazias à sua
// frente; senão, a regra é a mesma do Nim normal.
bool vence_misere(const vll& a) {
    ll x = 0;
    int grandes = 0, uns = 0;
    for (ll v : a) x ^= v, grandes += v > 1, uns += v == 1;
    if (grandes == 0) return uns % 2 == 0;
    return x != 0;
}

// Staircase Nim: a[i] moedas no degrau i (a[0] é o chão). Uma jogada
// move moedas de um degrau i > 0 para o degrau i - 1. Só os degraus
// ímpares importam: é um Nim com eles.
bool vence_escada(const vll& a) {
    ll x = 0;
    for (int i = 1; i < sz(a); i += 2) x ^= a[i];
    return x != 0;
}

// Nim de Moore (Nim_k): uma jogada retira objetos de 1 até k pilhas.
// A posição é perdedora se e somente se, em cada bit, o número de
// pilhas com aquele bit ligado é múltiplo de k + 1.
bool vence_moore(const vll& a, int k) {
    for (int b = 0; b < 62; b++) {
        int c = 0;
        for (ll v : a) c += v >> b & 1;
        if (c % (k + 1)) return true;
    }
    return false;
}
