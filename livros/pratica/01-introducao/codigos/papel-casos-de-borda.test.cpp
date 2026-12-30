// Confere o exercício de papel "papel-casos-de-borda": as entradas que
// derrubam as duas versões erradas e as respostas corretas.

// (a) Increasing Array com a resposta em int (o valor "visto" pelo
//     programa é o long long reduzido a 32 bits)
ll movimentos(const vll& x) {
    ll r = 0, mx = 0;
    for (ll v : x) mx = max(mx, v), r += mx - v;
    return r;
}

// (b) Repetitions que só atualiza a melhor sequência quando a letra muda
int repeticoes_errada(const string& s) {
    int melhor = 1, atual = 1;
    for (int i = 1; i < sz(s); i++) {
        if (s[i] == s[i - 1]) atual++;
        else melhor = max(melhor, atual), atual = 1;
    }
    return melhor;
}
int repeticoes(const string& s) {
    int melhor = 1, atual = 1;
    for (int i = 1; i < sz(s); i++) {
        atual = (s[i] == s[i - 1]) ? atual + 1 : 1;
        melhor = max(melhor, atual);
    }
    return melhor;
}

int main() {
    vll x = {1000000000, 1, 1, 1};
    assert(movimentos(x) == 2999999997LL);
    assert(movimentos({1000000000, 1, 1}) == 1999999998LL);  // ainda cabe
    assert(1999999998LL <= INT_MAX && 2999999997LL > INT_MAX);
    assert((int)(unsigned)2999999997LL == -1294967299);
    assert(repeticoes("ACGTTT") == 3 && repeticoes_errada("ACGTTT") == 1);
    assert(repeticoes("AAAA") == 4 && repeticoes_errada("AAAA") == 1);
    assert(repeticoes("ATTCGGGA") == 3 && repeticoes_errada("ATTCGGGA") == 3);
}
