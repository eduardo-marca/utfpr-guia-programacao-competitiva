// CSES 1717 (Christmas Party): permutações de n presentes sem ninguém
// ganhar o próprio: desarranjos, D(n) = (n - 1)(D(n-1) + D(n-2)).
// O(n).
// Cole aqui a inclusão-exclusão da apostila (inclusao-exclusao.cpp):
#include "capitulos/11-combinatoria-e-probabilidade/codigos/inclusao-exclusao.cpp"

int main() {
    int n;
    cin >> n;
    cout << desarranjos(n, 1000000007)[n] << '\n';
}
