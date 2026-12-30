// CSES 1729 (Stick Game): com x palitos e retiradas permitidas em P,
// quem tira o último vence. Para cada x de 1 a n, W se o jogador da vez
// vence, L se perde. DP das posições P e N. O(n k).
// Cole aqui as posições P e N da apostila (posicoes.cpp):
#include "capitulos/13-teoria-dos-jogos/codigos/posicoes.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vi p(k);
    for (int& x : p) cin >> x;
    vector<bool> vence = posicoes(n, p);
    string s(n, 'L');
    for (int x = 1; x <= n; x++)
        if (vence[x]) s[x - 1] = 'W';
    cout << s << '\n';
}
