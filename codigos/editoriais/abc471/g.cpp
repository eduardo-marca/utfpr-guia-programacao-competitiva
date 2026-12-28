#include <bits/stdc++.h>
using namespace std;

using u32 = uint32_t;
using u64 = uint64_t;
const u32 MOD = 998244353;  // primo, com raiz primitiva 3

u32 potencia(u64 b, u32 e) {
    u64 r = 1;
    for (; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}

// NTT de tamanho n (potência de 2). A ida deixa o resultado em ordem de bits
// invertidos e a volta parte dessa ordem. Assim não é preciso reordenar.
struct NTT {
    int n;
    vector<u32> raiz;  // raiz[m + j] = w^j, com w de ordem 2m
    NTT(int n) : n(n), raiz(max(n, 2)) {
        for (int m = 1; m < n; m *= 2) {
            u64 w = potencia(3, (MOD - 1) / (2 * m)), p = 1;
            for (int j = 0; j < m; j++, p = p * w % MOD) raiz[m + j] = p;
        }
    }
    void ida(vector<u32>& a) const {
        for (int m = n / 2; m >= 1; m /= 2)
            for (int i = 0; i < n; i += 2 * m)
                for (int j = 0; j < m; j++) {
                    u32 x = a[i + j], y = a[i + j + m];
                    a[i + j] = x + y >= MOD ? x + y - MOD : x + y;
                    a[i + j + m] = u64(x + MOD - y) * raiz[m + j] % MOD;
                }
    }
    void volta(vector<u32>& a) const {
        for (int m = 1; m < n; m *= 2)
            for (int i = 0; i < n; i += 2 * m)
                for (int j = 0; j < m; j++) {
                    u32 x = a[i + j];
                    u32 y = u64(a[i + j + m]) * raiz[m + j] % MOD;
                    a[i + j] = x + y >= MOD ? x + y - MOD : x + y;
                    a[i + j + m] = x >= y ? x - y : x + MOD - y;
                }
        reverse(a.begin() + 1, a.end());
        u64 inv = potencia(n, MOD - 2);
        for (u32& x : a) x = x * inv % MOD;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, m;
    u64 estado;
    cin >> n >> k >> estado >> m;
    vector<int> b(m), v(k);
    for (int& x : b) cin >> x;
    for (int& x : v) cin >> x;

    // c[d][x]: peso do par de símbolos (x, x + d). Cada elemento soma 1 em
    // c[0], e cada par de vizinhos subtrai 1. Como a ordem do par não
    // importa, basta d <= k / 2.
    const int D = k / 2 + 1;
    vector<vector<int>> c(D, vector<int>(k, 0));
    int ant = -1;
    for (int i = 0; i < n; i++) {
        int a;
        if (i < m) {
            a = b[i];
        } else {  // gerador do enunciado
            u32 x = ((estado >> 18) ^ estado) >> 27;
            int r = estado >> 59;
            u32 y = (u64(x) >> r) + (u64(x) << (32 - r));
            a = y % k;
            estado = estado * 6364136223846793005ULL + 2026081520260815ULL;
        }
        c[0][a]++;
        if (ant >= 0) {
            int d = a >= ant ? a - ant : a - ant + k;
            if (d < D) c[d][ant]--;
            else c[k - d][a]--;
        }
        ant = a;
    }

    int tam = 1;
    while (tam < 2 * k - 1) tam *= 2;
    NTT ntt(tam);
    vector<u32> total(tam, 0), p(tam), q(tam);
    for (int d = 0; d < D; d++) {
        fill(p.begin(), p.end(), 0);
        fill(q.begin(), q.end(), 0);
        for (int x = 0; x < k; x++) {
            int peso = c[d][x], y = x + d < k ? x + d : x + d - k;
            p[k - 1 - x] = peso < 0 ? peso + MOD : peso;  // invertido
            q[x] = v[x] & v[y];
        }
        ntt.ida(p);
        ntt.ida(q);
        // A NTT é linear: somamos os produtos e voltamos uma vez só.
        for (int i = 0; i < tam; i++)
            total[i] = (total[i] + u64(p[i]) * q[i]) % MOD;
    }
    ntt.volta(total);

    // A posição (k - 1 - x) + (x + desl) = k - 1 + desl guarda a resposta do
    // deslocamento desl, módulo k.
    vector<u32> resp(k, 0);
    for (int i = 0; i < 2 * k - 1; i++)
        resp[(i + 1) % k] = (resp[(i + 1) % k] + total[i]) % MOD;
    for (u32 x : resp) cout << x << '\n';
}
