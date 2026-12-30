// Verificador: BFS nos estados (célula, por onde entrou, interruptores).
#include "scripts/teste_solucao.hpp"
#include "sbc2026-l.cpp"
#undef main

// menor número de movimentos, ou -1; confere também o formato
int menor(const string& s) {
    istringstream in(s);
    int n, m;
    in >> n >> m;
    vector<string> g(n);
    for (auto& l : g) in >> l, assert(sz(l) == m);
    string extra;
    assert(!(in >> extra));
    assert(1 <= n && n <= 100 && 1 <= m && m <= 100);
    vector<vi> num(n, vi(m, -1));
    int d = 0, x = 0, ini = -1, fim = -1;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            char c = g[i][j];
            assert(string(".#*FX/\\").find(c) != string::npos);
            if (c == '/' || c == '\\') num[i][j] = d++;
            if (c == 'X') num[i][j] = x++;
            if (c == '*') assert(ini == -1), ini = i * m + j;
            if (c == 'F') assert(fim == -1), fim = i * m + j;
        }
    assert(d == x && d <= 10 && ini != -1 && fim != -1);
    // direções: 0 cima, 1 direita, 2 baixo, 3 esquerda; lado = por onde
    // entrou na célula (só importa nas diagonais)
    int di[] = {-1, 0, 1, 0}, dj[] = {0, 1, 0, -1};
    vi dist((n * m * 4) << d, -1);
    auto id = [&](int c, int lado, int mask) {
        return (c * 4 + lado) << d | mask;
    };
    vi fila = {id(ini, 0, 0)};
    dist[fila[0]] = 0;
    for (int a = 0; a < sz(fila); a++) {
        int e = fila[a], mask = e & ((1 << d) - 1);
        int lado = (e >> d) & 3, c = (e >> d) / 4, i = c / m, j = c % m;
        if (c == fim) return dist[e];
        auto vai = [&](int f) {
            if (dist[f] == -1) dist[f] = dist[e] + 1, fila.push_back(f);
        };
        if (g[i][j] == 'X') vai(id(c, 0, mask ^ 1 << num[i][j]));
        bool diag = g[i][j] == '/' || g[i][j] == '\\';
        for (int k = 0; k < 4; k++) {
            if (diag && k != lado) {
                bool barra = (g[i][j] == '/') ^ (mask >> num[i][j] & 1);
                // '/': cima-esquerda e baixo-direita; '\': cima-direita e
                // baixo-esquerda
                if (k != (barra ? 3 - lado : lado ^ 1)) continue;
            }
            int y = i + di[k], z = j + dj[k];
            if (y < 0 || z < 0 || y >= n || z >= m || g[y][z] == '#') continue;
            bool dg = g[y][z] == '/' || g[y][z] == '\\';
            vai(id(y * m + z, dg ? (k + 2) % 4 : 0, mask));
        }
    }
    return -1;
}

int main() {
    assert(menor("1 4\n*..F\n") == 3);
    // '/' leva da esquerda para cima; com o interruptor, para baixo
    assert(menor("3 3\n#.F\n*/#\nX##\n") == 3);
    assert(menor("3 3\nX##\n*/#\n#F#\n") == 5);
    assert(menor("3 3\nX##\n*/F\n###\n") == -1);
    // o número citado no texto
    assert(menor(roda("")) == 126793);
}
