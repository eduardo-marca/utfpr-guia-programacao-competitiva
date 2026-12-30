#include "posicoes.cpp"
#include "nim.cpp"
#include "grundy.cpp"
// força bruta: vence(estado) por recursão com memória sobre vetores
map<vll, bool> memo;
bool vence_bruto(vll a) {
    sort(all(a));
    if (memo.count(a)) return memo[a];
    bool r = false;
    for (int i = 0; i < sz(a) && !r; i++)
        for (ll k = 1; k <= a[i] && !r; k++) {
            vll b = a;
            b[i] -= k;
            if (!vence_bruto(b)) r = true;
        }
    return memo[a] = r;
}
int main() {
    mt19937 rng(167);
    for (int t = 0; t < 500; t++) {
        int n = 1 + rng() % 3;
        vll a(n);
        for (ll& v : a) v = rng() % 6;
        assert(vence_nim(a) == vence_bruto(a));
        auto [i, nv] = jogada_nim(a);
        if (vence_nim(a)) {
            assert(i >= 0 && nv < a[i] && nv >= 0);
            vll b = a; b[i] = nv;
            assert(!vence_nim(b));
        } else assert(i == -1);
    }
    assert(mex({0, 1, 3}) == 2 && mex({}) == 0 && mex({1, 2}) == 0 && mex({0, 0, 1}) == 2);
    // soma de dois jogos de subtração: força bruta nos pares x Grundy XOR
    for (int t = 0; t < 30; t++) {
        vi jog;
        for (int k = 1; k <= 5; k++) if (rng() % 2) jog.push_back(k);
        if (jog.empty()) jog.push_back(1);
        int N = 25;
        vi g = grundy_subtracao(N, jog);
        auto pos = posicoes(N, jog);
        for (int x = 0; x <= N; x++) assert(pos[x] == (g[x] != 0));
        vector<vector<bool>> w(N + 1, vector<bool>(N + 1, false));
        for (int s = 0; s <= 2 * N; s++)
            for (int x = 0; x <= N; x++) {
                int y = s - x;
                if (y < 0 || y > N) continue;
                bool r = false;
                for (int k : jog) {
                    if (k <= x && !w[x - k][y]) r = true;
                    if (k <= y && !w[x][y - k]) r = true;
                }
                w[x][y] = r;
            }
        for (int x = 0; x <= N; x++)
            for (int y = 0; y <= N; y++) assert(w[x][y] == ((g[x] ^ g[y]) != 0));
    }
    // jogo de Grundy: força bruta sobre multiconjuntos de pilhas
    map<vi, bool> m2;
    function<bool(vi)> vg = [&](vi a) -> bool {
        sort(all(a));
        if (m2.count(a)) return m2[a];
        bool r = false;
        for (int i = 0; i < sz(a) && !r; i++)
            for (int x = 1; 2 * x < a[i] && !r; x++) {
                vi b = a; b.erase(b.begin() + i); b.push_back(x); b.push_back(a[i] - x);
                if (!vg(b)) r = true;
            }
        return m2[a] = r;
    };
    vi gd = grundy_divisao(30);
    for (int n = 1; n <= 16; n++) assert(vg({n}) == (gd[n] != 0));
    vi gs = grundy_subtracao(13, {1, 3, 4});
    assert(gs == vi({0, 1, 0, 1, 2, 3, 2, 0, 1, 0, 1, 2, 3, 2}) && (gs[5] ^ gs[6] ^ gs[8]) == 0);
    assert(jogada_nim({3, 4, 5}) == make_pair(0, 1LL));
    for (int a = 1; a <= 10; a++) for (int b = 1; b <= 10; b++) assert(vg({a, b}) == ((gd[a] ^ gd[b]) != 0));
}
