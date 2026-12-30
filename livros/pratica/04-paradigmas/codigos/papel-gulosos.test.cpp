// Confere os contraexemplos do exercício de papel "papel-gulosos".
int main() {
    // (a) mochila 0/1, W = 10: (peso, valor) = (6, 7), (5, 5), (5, 5)
    vector<pll> it = {{6, 7}, {5, 5}, {5, 5}};
    ll W = 10, guloso = 0, usado = 0, otimo = 0;
    for (auto [p, v] : it)  // já em ordem de valor/peso decrescente
        if (usado + p <= W) usado += p, guloso += v;
    for (int m = 0; m < 8; m++) {
        ll p = 0, v = 0;
        for (int i = 0; i < 3; i++)
            if (m >> i & 1) p += it[i].first, v += it[i].second;
        if (p <= W) otimo = max(otimo, v);
    }
    assert(guloso == 7 && otimo == 10);
    // (b) intervalos [0,4), [3,6), [5,9): o mais curto é [3,6)
    vector<pll> iv = {{0, 4}, {3, 6}, {5, 9}};
    auto cruza = [](pll x, pll y) { return x.first < y.second && y.first < x.second; };
    assert(cruza(iv[1], iv[0]) && cruza(iv[1], iv[2]) && !cruza(iv[0], iv[2]));
    // (c) menor número concatenando "3" e "30"
    assert(string("3") < string("30") && string("330") > string("303"));
    vector<string> v = {"3", "30", "34", "5", "9"};
    sort(all(v), [](const string& a, const string& b) { return a + b < b + a; });
    string r;
    for (auto& s : v) r += s;
    assert(r == "3033459");
    vector<string> w = v;  // conferir contra todas as ordens
    sort(all(w));
    string melhor = "~";
    do {
        string t;
        for (auto& s : w) t += s;
        melhor = min(melhor, t);
    } while (next_permutation(all(w)));
    assert(melhor == r);
}
