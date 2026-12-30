// Recursos de C++ moderno muito usados em competição.
ll soma(const vector<ll>& a) {  // referência constante: não copia o vetor
    ll s = 0;
    for (ll x : a) s += x;
    return s;
}

int main() {
    auto x = 5;                  // auto: o compilador deduz o tipo (int)
    auto y = 5LL;                // long long
    vector<int> v = {3, 1, 2};

    for (int e : v) cout << e << ' ';   // e é uma CÓPIA de cada elemento
    cout << '\n';
    for (int& e : v) e *= 2;            // e é uma REFERÊNCIA: altera v
    for (int e : v) cout << e << ' ';
    cout << '\n';

    pair<string, int> p = {"ana", 30};
    auto [nome, idade] = p;             // structured binding
    cout << nome << ' ' << idade << '\n';
    map<string, int> m = {{"a", 1}, {"b", 2}};
    for (auto& [chave, valor] : m) cout << chave << '=' << valor << ' ';
    cout << '\n';

    int k = 10;
    auto soma_k = [&](int a) { return a + k; };  // lambda; [&] captura k
    cout << soma_k(5) << '\n';
    sort(all(v), [](int a, int b) { return a > b; });  // ordem decrescente
    for (int e : v) cout << e << ' ';
    cout << '\n';

    // Lambda recursiva: recebe a si mesma como primeiro parâmetro
    auto fib = [&](auto&& self, int n) -> ll {
        return n < 2 ? n : self(self, n - 1) + self(self, n - 2);
    };
    cout << fib(fib, 10) << ' ' << soma({1, 2, 3}) << ' ' << x + y << '\n';
}
