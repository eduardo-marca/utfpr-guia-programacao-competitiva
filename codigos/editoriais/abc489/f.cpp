#include <bits/stdc++.h>
using namespace std;

const long long INF = 2000000000000000000;  // maior que qualquer W

// Resumo de uma cadeia lida a partir da direção 0.
struct Resumo {
    long long tam = 0;           // número de caracteres
    array<long long, 6> f{};     // f[d]: quantos F são lidos na direção d
    int giro = 0;                // direção final, de 0 a 5

    // Acrescenta a cadeia b no fim desta. Os valores param em INF.
    void junta(const Resumo& b) {
        tam = min(INF, tam + b.tam);
        for (int d = 0; d < 6; d++) {
            long long& x = f[(giro + d) % 6];
            x = min(INF, x + b.f[d]);
        }
        giro = (giro + b.giro) % 6;
    }
};

int main() {
    string s;
    int k;
    long long w;
    cin >> s >> k >> w;

    Resumo esq, dir;  // os caracteres L e R
    esq.tam = dir.tam = 1;
    esq.giro = 1;
    dir.giro = 5;

    // t[i]: resumo de T_i, que é S com cada F trocado por T_{i-1}
    vector<Resumo> t(k + 1);
    t[0].tam = t[0].f[0] = 1;
    for (int i = 1; i <= k; i++)
        for (char c : s)
            t[i].junta(c == 'F' ? t[i - 1] : c == 'L' ? esq : dir);

    // Prefixo de tamanho w: junta os blocos inteiros que cabem e desce
    // um nível dentro do primeiro que não cabe.
    Resumo p;
    int nivel = k;
    while (p.tam < w) {
        if (t[nivel].tam <= w - p.tam) {  // só acontece com T_K inteira
            p.junta(t[nivel]);
            break;
        }
        for (char c : s) {
            const Resumo& b = c == 'F' ? t[nivel - 1] : c == 'L' ? esq : dir;
            if (b.tam > w - p.tam) break;
            p.junta(b);
        }
        nivel--;
    }

    // Mantendo k[d] movimentos em cada direção, a volta à origem exige
    // k0 - k3 = k4 - k1 = k2 - k5 = x. O custo é a soma de |x - dif|.
    auto& f = p.f;
    array<long long, 3> dif = {f[0] - f[3], f[4] - f[1], f[2] - f[5]};
    sort(dif.begin(), dif.end());
    long long lo = -min({f[3], f[1], f[5]});
    long long hi = min({f[0], f[4], f[2]});
    long long x = clamp(dif[1], lo, hi);  // a mediana, se for permitida

    long long resp = 0;
    for (long long y : dif) resp += abs(x - y);
    cout << resp << '\n';
}
