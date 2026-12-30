#include "dados.cpp"
int main() {
    for (int n = 0; n <= 300; n++) {
        vll memo(n + 1, -1);
        assert(formas_memo(n, memo) == formas_tabela(n));
    }
    assert(formas_tabela(3) == 4);   // 1+1+1, 1+2, 2+1, 3
    assert(formas_tabela(1000000) == formas_tabela(1000000));
}
