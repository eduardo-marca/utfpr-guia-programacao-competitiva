// CSES 1732 (Finding Borders): todos os tamanhos de bordas (prefixos
// que também são sufixos, sem ser a string toda), em ordem crescente.
// As bordas de s são pi[n-1], pi[pi[n-1]-1], ... O(n).
// Cole aqui a função de prefixo da apostila (kmp.cpp):
#include "capitulos/14-strings/codigos/kmp.cpp"

int main() {
    string s;
    cin >> s;
    vi pi = prefixo(s), bordas;
    for (int k = pi.back(); k > 0; k = pi[k - 1]) bordas.push_back(k);
    reverse(all(bordas));
    for (int i = 0; i < sz(bordas); i++)
        cout << bordas[i] << (i + 1 < sz(bordas) ? " " : "");
    cout << '\n';
}
