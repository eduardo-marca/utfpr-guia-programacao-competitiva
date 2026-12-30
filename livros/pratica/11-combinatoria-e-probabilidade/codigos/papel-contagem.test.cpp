// Confere o exercício de papel "papel-contagem".
int main() {
    auto C = [](ll n, ll k) {
        ll r = 1;
        for (ll i = 0; i < k; i++) r = r * (n - i) / (i + 1);
        return r;
    };
    // (a) senhas de 4 dígitos com pelo menos um 7: 10^4 - 9^4
    assert(10000 - 6561 == 3439);
    // (b) anagramas de BANANA: 6! / (3! 2!) = 60
    assert(720 / (6 * 2) == 60);
    // (c) x1 + x2 + x3 = 10 com xi >= 1: C(9, 2) = 36
    int c = 0;
    for (int a = 1; a <= 10; a++)
        for (int b = 1; a + b < 10; b++) c++;
    assert(c == 36 && C(9, 2) == 36);
    // (d) caminhos na grade 4x3 (direita/cima): C(7, 3) = 35
    assert(C(7, 3) == 35);
    // (e) comitês de 3 em 5 homens e 4 mulheres com pelo menos 1 mulher:
    //     C(9,3) - C(5,3) = 84 - 10 = 74
    assert(C(9, 3) - C(5, 3) == 74);
    //     o erro "escolhe 1 mulher e depois 2 quaisquer" dá 4 * C(8,2)
    assert(4 * C(8, 2) == 112);
}
