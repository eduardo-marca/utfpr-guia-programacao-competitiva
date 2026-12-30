// Confere o exercício de papel "papel-prefixo".
// Cole aqui a função de prefixo e a função Z da apostila:
#include "capitulos/14-strings/codigos/kmp.cpp"
#include "capitulos/14-strings/codigos/z.cpp"

int main() {
    string s = "aabaaab";
    assert((prefixo(s) == vi{0, 1, 0, 1, 2, 2, 3}));
    assert((funcao_z(s) == vi{0, 1, 0, 2, 3, 1, 0}));
    // (c) bordas de s: 3 ("aab") e 0; menor período 7 - 3 = 4
    assert(periodo(s) == 4);
    // (d) ocorrências de "aab" em s: posições 0 e 4
    assert((kmp("aab", s) == vi{0, 4}));
}
