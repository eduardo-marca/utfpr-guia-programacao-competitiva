// CSES 1111 (Longest Palindrome): maior substring palíndroma.
// Manacher, O(n).
// Cole aqui o algoritmo de Manacher da apostila (manacher.cpp):
#include "capitulos/14-strings/codigos/manacher.cpp"

int main() {
    string s;
    cin >> s;
    auto [ini, tam] = maior_palindromo(s);
    cout << s.substr(ini, tam) << '\n';
}
