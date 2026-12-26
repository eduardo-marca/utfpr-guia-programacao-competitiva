// Paridade de uma permutação p de 0..n-1: 0 se par, 1 se ímpar.
// Uma permutação com c ciclos (contando os pontos fixos) é produto de
// n - c transposições, então a paridade é (n - c) mod 2. O(n).
// Toda troca de dois elementos muda a paridade: esse é o invariante.
int paridade(const vi& p) {
    int n = sz(p), c = 0;
    vector<bool> vis(n, false);
    for (int i = 0; i < n; i++)
        if (!vis[i]) {
            c++;
            for (int j = i; !vis[j]; j = p[j]) vis[j] = true;
        }
    return (n - c) % 2;
}
// Quebra-cabeça deslizante r x c (o 15 é o caso 4 x 4): g[i][j] em
// 0..r*c-1, com 0 sendo o espaço vazio. Resolvível (chegar a 1, 2, ...,
// r*c - 1 com o vazio no fim) se e só se a paridade da permutação das
// r*c casas, somada à distância de Manhattan do vazio até o canto
// inferior direito, for par.
bool resolvivel(const vector<vi>& g) {
    int r = sz(g), c = sz(g[0]);
    vi p;
    int zi = 0, zj = 0;                   // posição do vazio
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++) {
            if (g[i][j] == 0) zi = i, zj = j;
            p.push_back(g[i][j] == 0 ? r * c - 1 : g[i][j] - 1);
        }
    return (paridade(p) + (r - 1 - zi) + (c - 1 - zj)) % 2 == 0;
}
