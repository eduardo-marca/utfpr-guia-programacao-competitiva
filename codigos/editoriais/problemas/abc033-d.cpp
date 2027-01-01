#include <bits/stdc++.h>
using namespace std;

struct Vetor {
    long long x, y;
};
long long escalar(Vetor a, Vetor b) { return a.x * b.x + a.y * b.y; }
long long vetorial(Vetor a, Vetor b) { return a.x * b.y - a.y * b.x; }
bool de_cima(Vetor a) { return a.y > 0 || (a.y == 0 && a.x > 0); }

int main() {
    int n;
    cin >> n;
    vector<Vetor> p(n);
    for (auto& a : p) cin >> a.x >> a.y;

    long long retos = 0, obtusos = 0;
    int m = n - 1;
    for (int i = 0; i < n; i++) {
        vector<Vetor> v;
        for (int j = 0; j < n; j++) {
            if (j != i) v.push_back({p[j].x - p[i].x, p[j].y - p[i].y});
        }
        sort(v.begin(), v.end(), [](Vetor a, Vetor b) {
            if (de_cima(a) != de_cima(b)) return de_cima(a);
            return vetorial(a, b) > 0;
        });
        // a: primeiro com ângulo >= 90; b: > 90; c: > 180 (em relação a j).
        int a = 0, b = 0, c = 0;
        for (int j = 0; j < m; j++) {
            auto menor = [&](int k) { return vetorial(v[j], v[k % m]) > 0; };
            auto prod = [&](int k) { return escalar(v[j], v[k % m]); };
            a = max(a, j + 1);
            while (a < j + m && menor(a) && prod(a) > 0) a++;
            b = max(b, a);
            while (b < j + m && menor(b) && prod(b) >= 0) b++;
            c = max(c, b);
            while (c < j + m && menor(c)) c++;
            retos += b - a;
            obtusos += c - b;
        }
    }
    long long total = (long long)n * (n - 1) * (n - 2) / 6;
    cout << total - retos - obtusos << ' ' << retos << ' ' << obtusos << '\n';
}
