#include "retirar-dividir.cpp"
#include "wythoff.cpp"
#include "fibonacci-nim.cpp"
#include "euclides-jogo.cpp"
mt19937_64 rng(13);

// Kayles direto: fila de pinos, derruba 1 ou 2 vizinhos (divide a fila)
void testa_kayles() {
    int N = 300;
    vi g(N + 1, 0);
    for (int x = 1; x <= N; x++) {
        vi viz;
        for (int k = 1; k <= 2 && k <= x; k++)
            for (int a = 0; a + k <= x; a++) viz.push_back(g[a] ^ g[x - k - a]);
        g[x] = mex(viz);
    }
    for (int x = 0; x <= N; x++) assert(kayles(x) == g[x]);
    vi d = grundy_octal("07", N);       // Dawson: tira exatamente 2
    vi e(N + 1, 0);
    for (int x = 2; x <= N; x++) {
        vi viz;
        for (int a = 0; a + 2 <= x; a++) viz.push_back(e[a] ^ e[x - 2 - a]);
        e[x] = mex(viz);
    }
    for (int x = 0; x <= N; x++) assert(dawson(x) == e[x] && d[x] == e[x]);
    assert(kayles(1000000000000LL) == g[71 + (1000000000000LL - 71) % 12]);
}

void testa_lasker() {
    int N = 80;
    vi g(N + 1, 0);
    for (int x = 1; x <= N; x++) {
        vi viz;
        for (int t = 0; t < x; t++) viz.push_back(g[t]);
        for (int a = 1; 2 * a <= x; a++) viz.push_back(g[a] ^ g[x - a]);
        g[x] = mex(viz);
    }
    for (int x = 0; x <= N; x++) assert(lasker(x) == g[x]);
}

void testa_wythoff() {
    int N = 80;
    vector<vector<bool>> p(N + 1, vector<bool>(N + 1, false));   // p: perde
    for (int x = 0; x <= N; x++)
        for (int y = 0; y <= N; y++) {
            bool n = false;
            for (int t = 1; t <= x && !n; t++) n = p[x - t][y];
            for (int t = 1; t <= y && !n; t++) n = p[x][y - t];
            for (int t = 1; t <= min(x, y) && !n; t++) n = p[x - t][y - t];
            p[x][y] = !n;
        }
    for (int x = 0; x <= N; x++)
        for (int y = 0; y <= N; y++) {
            assert(wythoff_perde(x, y) == p[x][y]);
            pll r = wythoff_jogada(x, y);
            if (p[x][y]) { assert(r.first == -1); continue; }
            ll dx = x - r.first, dy = y - r.second;
            assert(r.first >= 0 && r.second >= 0 && dx >= 0 && dy >= 0);
            assert((dx > 0) + (dy > 0) >= 1 && (dx == dy || dx == 0 || dy == 0));
            assert(p[r.first][r.second]);
        }
    // valores grandes: a jogada leva a uma posição P alcançável
    for (int t = 0; t < 20000; t++) {
        ll x = rng() % (ll)1e18, y = rng() % (ll)1e18;
        if (t % 4 == 0) { ll k = rng() % (ll)6e17; x = wythoff_a(k), y = x + k; }
        pll r = wythoff_jogada(x, y);
        if (r.first == -1) { assert(wythoff_perde(x, y)); continue; }
        assert(!wythoff_perde(x, y) && wythoff_perde(r.first, r.second));
        ll dx = x - r.first, dy = y - r.second;
        assert(dx >= 0 && dy >= 0 && (dx == dy || dx == 0 || dy == 0));
    }
    // a_k é floor(k phi): confere com a sequência gerada pelo mex
    vector<bool> usado(1000, false);
    for (ll k = 0, a = 0; k < 300; k++) {
        while (usado[a]) a++;
        assert(wythoff_a(k) == a);
        usado[a] = usado[a + k] = true;
    }
}

void testa_fibonacci() {
    int N = 70;
    // v[n][m]: quem joga vence com n objetos e limite m
    vector<vector<bool>> v(N + 1, vector<bool>(2 * N + 2, false));
    for (int n = 1; n <= N; n++)
        for (int m = 1; m <= 2 * N + 1; m++) {
            bool w = false;
            for (int t = 1; t <= min(n, m) && !w; t++)
                w = (t == n) || !v[n - t][min(2 * t, 2 * N + 1)];
            v[n][m] = w;
        }
    for (int n = 1; n <= N; n++)
        for (int m = 1; m <= 2 * N + 1; m++) {
            ll t = fibonacci_nim(n, m);
            assert((t > 0) == v[n][m]);
            if (t > 0) assert(t <= min(n, m) && (t == n || !v[n - t][min<ll>(2 * t, 2 * N + 1)]));
        }
    set<ll> fib = {1, 2, 3, 5, 8, 13, 21, 34, 55};
    for (int n = 2; n <= N; n++) assert((fibonacci_nim(n, n - 1) == 0) == fib.count(n));
}

void testa_euclides() {
    int N = 120;
    vector<vector<int>> w(N + 1, vector<int>(N + 1, 0));
    for (int s = 2; s <= 2 * N; s++)
        for (int a = 1; a <= N; a++) {
            int b = s - a;
            if (b < 1 || b > N) continue;
            int x = max(a, b), y = min(a, b), r = 0;
            for (int t = y; t <= x && !r; t += y)
                r = (x - t == 0) || !w[x - t][y];
            w[a][b] = r;
        }
    for (int a = 1; a <= N; a++)
        for (int b = 1; b <= N; b++) assert(euclides_vence(a, b) == (bool)w[a][b]);
}

int main() {
    testa_kayles(), testa_lasker(), testa_wythoff();
    testa_fibonacci(), testa_euclides();
}
