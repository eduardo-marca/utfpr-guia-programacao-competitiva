#include "dois-ponteiros.cpp"
int main() {
    mt19937 rng(13);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 12;
        vll a(n);
        for (ll& v : a) v = rng() % 15;
        ll x = rng() % 30;
        bool par = false, tres = false;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                par |= a[i] + a[j] == x;
                for (int k = j + 1; k < n; k++) tres |= a[i] + a[j] + a[k] == x;
            }
        assert(tres_soma(a, x) == tres);
        int melhor = 0;
        for (int l = 0; l < n; l++) {
            ll s = 0;
            for (int r = l; r < n; r++) { s += a[r]; if (s <= x) melhor = max(melhor, r - l + 1); }
        }
        assert(maior_subvetor_soma_ate(a, x) == melhor);
        sort(all(a));
        auto [i, j] = par_com_soma(a, x);
        if (par) assert(i >= 0 && i < j && a[i] + a[j] == x);
        else assert(i == -1 && j == -1);
    }
}
