// Macro de depuração: só imprime (em cerr) se compilado com -DLOCAL.
// No juiz LOCAL não existe, então as chamadas somem sozinhas.
// Uso: dbg(x, v[i], i + j);  ->  [linha 12] x, v[i], i + j = 3 7 5
#ifdef LOCAL
template <class... T> void dbg_(T&&... x) { ((cerr << ' ' << x), ...); }
#define dbg(...) cerr << "[linha " << __LINE__ << "] " << #__VA_ARGS__ \
                      << " =", dbg_(__VA_ARGS__), cerr << endl
#else
#define dbg(...)
#endif

int main() {
    int a = 3, b = 4;
    dbg(a, b, a * b);
    cout << a * b << '\n';
}
