// Para os .test.cpp do livro de exercícios e dos editoriais: roda o main de uma solução
// completa com uma entrada dada e devolve a saída, para comparar com uma
// força bruta.
//
//   #include "scripts/teste_solucao.hpp"
//   #include "cses-1746.cpp"           // o main da solução vira solucao()
//   #undef main
//   int main() { assert(roda("3 5\n2 0 2\n") == "3\n"); }
//
// O main da solução vira uma função void: ele não pode ter "return 0;"
// (sem return, o main do C++ já devolve 0) e não pode guardar estado em
// variáveis globais ou static, porque roda() o chama várias vezes.
#pragma once
void solucao();
#define main() main_da_solucao_ignorado; void solucao()

inline string roda(const string& entrada) {
    // Na libstdc++, a primeira chamada a sync_with_stdio(false) troca os
    // buffers de cin e cout e desfaria o redirecionamento abaixo. Feita
    // aqui antes, a chamada da solução não muda mais nada.
    ios::sync_with_stdio(false);
    istringstream in(entrada);
    ostringstream out;
    streambuf* antigo_in = cin.rdbuf(in.rdbuf());
    streambuf* antigo_out = cout.rdbuf(out.rdbuf());
    cin.clear();
    solucao();
    cout.flush();
    cin.rdbuf(antigo_in);
    cout.rdbuf(antigo_out);
    cin.clear();
    return out.str();
}
