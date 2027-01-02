// Problema C: todas as strings de tamanho 2 a 4, em todas as bases, contra
// a busca em todos os inteiros com até 4 algarismos; e o caso mais pesado.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

string na_base(int v, int b) {
    return v == 0 ? "" : na_base(v / b, b) + to_string(v % b);
}

int main() {
    for (int b = 2; b <= 9; b++) {
        map<string, string> certo;  // algarismos ordenados -> respostas
        for (int v = 1; v < 10000; v++) {
            string x = to_string(v), y = na_base(v, b);
            sort(x.begin(), x.end());
            sort(y.begin(), y.end());
            if (x == y) certo[x] += to_string(v) + "\n";
        }
        for (int tam = 2, lim = b * b; tam <= 4; tam++, lim *= b)
            for (int c = 1; c < lim; c++) {
                string s;
                for (int i = 0, r = c; i < tam; i++, r /= b)
                    s += char('0' + r % b);
                string chave = s;
                sort(chave.begin(), chave.end());
                assert(roda(s + "\n" + to_string(b) + "\n") == certo[chave]);
            }
    }
    roda("76543210\n8\n");  // 8! ordens
}
