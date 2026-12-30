// Codeforces 126B (Password): maior substring t que é prefixo, sufixo
// e aparece também no meio de s (nem no começo nem no fim). As
// candidatas são as bordas de s; a borda de tamanho L aparece no meio
// se algum pi[i] >= L com i < n - 1. O(n).
// Cole aqui a função de prefixo da apostila (kmp.cpp):
#include "capitulos/14-strings/codigos/kmp.cpp"

int main() {
    string s;
    cin >> s;
    int n = sz(s);
    vi pi = prefixo(s);
    int meio = 0;                       // maior pi fora da última posição
    for (int i = 0; i + 1 < n; i++) meio = max(meio, pi[i]);
    int L = pi[n - 1];
    while (L > 0 && L > meio) L = pi[L - 1];  // próxima borda menor
    if (L == 0) cout << "Just a legend\n";
    else cout << s.substr(0, L) << '\n';
}
