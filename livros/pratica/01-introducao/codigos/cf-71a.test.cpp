// Confere os casos do texto, inclusive a borda de exatamente 10 letras.
#include "scripts/teste_solucao.hpp"
#include "cf-71a.cpp"
#undef main

int main() {
    assert(roda("4\nabacate\ninternacionalizacao\nparalelepipedo\n"
                "abcdefghij\n") ==
           "abacate\ni17o\np12o\nabcdefghij\n");
    assert(roda("2\nabcdefghijk\na\n") == "a9k\na\n");  // 11 letras e 1
    assert(string("internacionalizacao").size() == 19 &&
           string("paralelepipedo").size() == 14);
}
