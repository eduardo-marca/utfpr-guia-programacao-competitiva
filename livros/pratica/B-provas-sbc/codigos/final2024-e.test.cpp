// Contra todas as sequências que sobem e depois descem.
#include "scripts/teste_solucao.hpp"
#include "final2024-e.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    assert(roda("5\n4 2 0 0 1\n") == "*\n");
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    int sim = 0;
    for (int rep = 0; rep < 6000; rep++) {
        int n = al(1, 8);
        set<string> todas;                       
        vector<vi> seqs;
        for (int m = 0; m < 1 << (n - 1); m++) {
            vi a, b;
            for (int v = 1; v < n; v++) (m >> (v - 1) & 1 ? a : b).push_back(v);
            a.push_back(n);
            a.insert(a.end(), b.rbegin(), b.rend());
            seqs.push_back(a);
        }
        vi a = seqs[rng() % sz(seqs)];
        if (rep % 2) shuffle(all(a), rng);
        for (int& x : a) if (al(0, 1)) x = 0;
        a[al(0, n - 1)] = 0;
        for (auto& s : seqs) {
            bool ok = true;
            for (int i = 0; i < n; i++) ok &= !a[i] || a[i] == s[i];
            if (ok) todas.insert(lin(s));
        }
        string r = roda(to_string(n) + "\n" + lin(a));
        assert(todas.empty() ? r == "*\n" : todas.count(r));
        sim += !todas.empty();
    }
    assert(sim > 3000 && sim < 5900);
}
