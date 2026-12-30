// Confere as contas do exercício de papel "papel-interativo".
int main() {
    // (a) [1, 1e9] com perguntas "x <= m?": ceil(log2(1e9)) = 30
    int q = 0;
    for (ll tam = 1000000000; tam > 1; tam = (tam + 1) / 2) q++;
    assert(q == 30);
    // (b) com 25 perguntas, no máximo 2^25 = 33554432 candidatos
    assert((1 << 25) == 33554432);
    // (c) resposta "<", "=" ou ">": cada pergunta divide em 3 partes;
    //     ceil(log3(1e9)) = 19
    int q3 = 0;
    for (ll p = 1; p < 1000000000; p *= 3) q3++;
    assert(q3 == 19);
}
