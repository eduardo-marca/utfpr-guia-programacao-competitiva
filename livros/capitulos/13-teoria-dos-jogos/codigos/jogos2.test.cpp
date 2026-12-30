#include "nim-variacoes.cpp"
#include "retroanalise.cpp"
#include "minimax.cpp"
// força bruta para jogos com pilhas pequenas
map<vll, bool> memo;
int modo, K;
bool vence(vll a) {
    if (modo != 1) sort(all(a));
    auto it = memo.find(a);
    if (it != memo.end()) return it->second;
    bool r = false, algum = false;
    int n = sz(a);
    if (modo == 0) {                                // misère
        for (int i = 0; i < n && !r; i++)
            for (ll t = 1; t <= a[i] && !r; t++) { algum = true; vll b = a; b[i] -= t; if (!vence(b)) r = true; }
        if (!algum) r = true;                       // não há objetos: quem tirou o último perdeu
    } else if (modo == 1) {                         // escada
        for (int i = 1; i < n && !r; i++)
            for (ll t = 1; t <= a[i] && !r; t++) { vll b = a; b[i] -= t, b[i - 1] += t; if (!vence(b)) r = true; }
    } else {                                        // Moore: escolhe máscara de até K pilhas
        for (int m = 1; m < (1 << n) && !r; m++) {
            if (__builtin_popcount(m) > K) continue;
            // todas as formas de retirar >= 1 de cada pilha da máscara
            vll b = a;
            function<void(int)> rec = [&](int i) {
                if (r) return;
                if (i == n) { if (b != a && !vence(b)) r = true; return; }
                if (!(m >> i & 1)) { rec(i + 1); return; }
                for (ll t = 1; t <= a[i]; t++) { b[i] = a[i] - t; rec(i + 1); }
                b[i] = a[i];
            };
            rec(0);
        }
    }
    return memo[a] = r;
}
// minimax simples, sem poda
int mm(string& t, bool vezX) {
    int w = vencedor(t);
    if (w != 0 || count(all(t), '.') == 0) return w;
    int best = vezX ? -2 : 2;
    for (int i = 0; i < 9; i++) if (t[i] == '.') {
        t[i] = vezX ? 'X' : 'O';
        int v = mm(t, !vezX);
        t[i] = '.';
        best = vezX ? max(best, v) : min(best, v);
    }
    return best;
}
int main() {
    mt19937 rng(311);
    for (modo = 0; modo < 3; modo++) {
        for (K = 1; K <= (modo == 2 ? 3 : 1); K++) {
            memo.clear();
            for (int t = 0; t < 300; t++) {
                int n = 1 + rng() % (modo == 2 ? 4 : 4);
                vll a(n);
                for (auto& v : a) v = rng() % (modo == 1 ? 3 : 4);
                bool esp = vence(a);
                bool got = modo == 0 ? vence_misere(a) : modo == 1 ? vence_escada(a) : vence_moore(a, K);
                assert(esp == got);
            }
        }
    }
    // retroanálise contra iteração de ponto fixo
    for (int t = 0; t < 500; t++) {
        int n = 1 + rng() % 10;
        vector<vi> adj(n);
        for (int v = 0; v < n; v++) for (int u = 0; u < n; u++) if (rng() % 4 == 0) adj[v].push_back(u);
        vi r(n, 0);
        for (bool mudou = true; mudou;) {
            mudou = false;
            for (int v = 0; v < n; v++) {
                if (r[v]) continue;
                bool ganha = false, todos = true;
                for (int u : adj[v]) { ganha |= r[u] == -1; todos &= r[u] == 1; }
                if (ganha) r[v] = 1, mudou = true;
                else if (todos) r[v] = -1, mudou = true;
            }
        }
        assert(retroanalise(n, adj) == r);
    }
    // alfa-beta contra minimax em posições aleatórias alcançáveis
    assert(valor(".........", true) == 0);
    for (int t = 0; t < 300; t++) {
        string s = ".........";
        bool vez = true;
        int k = rng() % 7;
        for (int j = 0; j < k && vencedor(s) == 0; j++) {
            int i; do i = rng() % 9; while (s[i] != '.');
            s[i] = vez ? 'X' : 'O', vez = !vez;
        }
        string c = s;
        assert(valor(s, vez) == mm(c, vez));
    }
}
