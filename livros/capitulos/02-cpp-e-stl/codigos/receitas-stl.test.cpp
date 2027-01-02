// Testa as receitas e confere o que as tabelas da seção 2.10 afirmam.
#include "receitas-stl.cpp"
#include <ext/pb_ds/assoc_container.hpp>
int main() {
    mt19937 rng(2026);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 8 + 1;
        vi v(n);
        for (int& x : v) x = rng() % 6;
        vi d = v, r = v;
        decrescente(d);
        for (int i = 0; i + 1 < n; i++) assert(d[i] >= d[i + 1]);
        sem_repetidos(r);
        set<int> s(all(v));
        assert(r == vi(all(s)));
        vi id = ordem(v);
        for (int i = 0; i + 1 < n; i++)
            assert(pii(v[id[i]], id[i]) < pii(v[id[i + 1]], id[i + 1]));
        int im = 0;
        for (int i = 0; i < n; i++) if (v[i] > v[im]) im = i;
        assert(indice_maior(v) == im);
        for (int x = -1; x < 8; x++) {
            int b = -1;
            for (int y : v) if (y < x) b = max(b, y);
            assert(anterior(s, x) == b);
            multiset<int> ms(all(v));
            int c = ms.count(x);
            assert(tira_um(ms, x) == (c > 0) && (int)ms.count(x) == max(0, c - 1));
        }
        int mf = -1, q = 0;
        for (int x = 0; x < 6; x++) if (count(all(v), x) > q) q = count(all(v), x), mf = x;
        assert(mais_frequente(v) == mf);
        map<int, int> m, e;
        for (int i = 0; i < n; i++) { m[i] = v[i]; if (v[i]) e[i] = v[i]; }
        limpa_zeros(m);
        assert(m == e);
    }
    assert(soma_algarismos("9075") == 21);
    for (ll k : {0LL, 1LL, 2LL, 3LL, 94906267LL, 1999999999LL, 2000000000LL})
        for (ll x : {k * k - 1, k * k, k * k + 1})
            if (x >= 0 && x <= (ll)4e18) { ll r = raiz(x); assert(r * r <= x && (r + 1) * (r + 1) > x); }

    // vector e string
    vi v = {4, 1, 7, 1};
    assert(v.front() == 4 && v.back() == 1);
    v.insert(v.begin() + 1, 9); assert(v == vi({4, 9, 1, 7, 1}));
    v.erase(v.begin()); assert(v == vi({9, 1, 7, 1}));
    v.erase(v.begin() + 1, v.begin() + 3); assert(v == vi({9, 1}));
    v.resize(4); assert(v == vi({9, 1, 0, 0}));
    v.resize(5, 3); assert(v.back() == 3);
    v.assign(2, 8); assert(v == vi({8, 8}));
    string s = "maratona";
    assert(s.substr(2) == "ratona" && s.substr(2, 3) == "rat");
    assert(s.find("ra") == 2 && s.find('z') == string::npos);
    s.pop_back(); s += 'X'; assert(s == "maratonX");
    assert(stoi("42") == 42 && stoll("9000000000") == 9000000000LL && to_string(42) == "42");
    assert(toupper('b') == 'B' && isdigit('7') && isalpha('q') && 'c' - 'a' == 2);
    assert(string(3, 'a') == "aaa" && string("abc") < string("abd") && string("Z") < string("a"));
    // pares e tuplas
    tuple<int, string, double> tp = {1, "a", 2.5};
    assert(get<0>(tp) == 1 && get<2>(tp) == 2.5 && pii(1, 9) < pii(2, 0) && pii(1, 2) < pii(1, 3));
    // associativos
    set<int> st = {10, 20, 30};
    assert(!st.insert(20).second && st.insert(5).second);
    assert(*st.begin() == 5 && *st.rbegin() == 30 && *st.lower_bound(20) == 20 && *st.upper_bound(20) == 30);
    assert(st.erase(99) == 0 && st.count(10) == 1);
    map<string, int> mp;
    assert(mp["x"] == 0 && mp.size() == 1 && mp.count("y") == 0 && mp.size() == 1);
    // algoritmos
    vi w = {1, 2, 2, 5};
    assert(lower_bound(all(w), 2) - w.begin() == 1 && upper_bound(all(w), 2) - w.begin() == 3);
    assert(binary_search(all(w), 5) && count(all(w), 2) == 2 && find(all(w), 9) == w.end());
    assert(accumulate(all(w), 0LL) == 10);
    vi g(2, 2000000000); assert(accumulate(all(g), 0LL) == 4000000000LL);
    rotate(w.begin(), w.begin() + 1, w.end()); assert(w == vi({2, 2, 5, 1}));
    assert(any_of(all(w), [](int x) { return x == 5; }) && !all_of(all(w), [](int x) { return x == 5; }));
    vi ps(4); partial_sum(all(w), ps.begin()); assert(ps == vi({2, 4, 9, 10}));
    // números
    assert(min({3, 1, 2}) == 1 && max({3, 1, 2}) == 3 && clamp(15, 0, 10) == 10);
    assert(llround(2.5) == 3 && llround(-2.5) == -3 && floor(-2.5) == -3 && ceil(-2.5) == -2);
    assert(gcd(12, 18) == 6 && lcm(4LL, 6LL) == 12 && abs(-3LL) == 3);
    assert((ll)pow(10, 2) == 100 && __lg(44) == 5);
}
