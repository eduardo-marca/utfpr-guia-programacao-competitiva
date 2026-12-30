// Função de hash resistente a casos de teste "anti-hash".
// Baseada no gerador splitmix64, com uma semente aleatória por execução.
// Uso: unordered_map<ll, int, HashSeguro> m;   unordered_set<ll, HashSeguro> s;
struct HashSeguro {
    static ull splitmix64(ull x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(ull x) const {
        static const ull semente =
            chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + semente);
    }
    size_t operator()(pair<ll, ll> p) const {  // também aceita pares
        return (*this)(p.first * 31 + (*this)(p.second));
    }
};
