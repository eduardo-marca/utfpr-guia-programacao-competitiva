// Inteiro módulo MOD (primo), com as quatro operações.
// Divisão usa o pequeno teorema de Fermat: x^(-1) = x^(MOD-2).
// Mint a = 5, b = a / 3 + 2; cout << b.pow(10) << '\n';
const ll MOD = 1000000007;

struct Mint {
    ll v;                                   // sempre em [0, MOD)
    Mint(ll x = 0) : v(x % MOD) { if (v < 0) v += MOD; }
    Mint operator+(Mint o) const { return Mint(v + o.v); }
    Mint operator-(Mint o) const { return Mint(v - o.v); }
    Mint operator*(Mint o) const { return Mint(v * o.v); }
    Mint pow(ll e) const {                  // exponenciação rápida, e >= 0
        Mint r = 1, b = *this;
        for (; e > 0; e >>= 1, b = b * b)
            if (e & 1) r = r * b;
        return r;
    }
    Mint inv() const { return pow(MOD - 2); }   // v != 0
    Mint operator/(Mint o) const { return *this * o.inv(); }
    Mint& operator+=(Mint o) { return *this = *this + o; }
    Mint& operator-=(Mint o) { return *this = *this - o; }
    Mint& operator*=(Mint o) { return *this = *this * o; }
    Mint& operator/=(Mint o) { return *this = *this / o; }
    bool operator==(Mint o) const { return v == o.v; }
    bool operator!=(Mint o) const { return v != o.v; }
    friend ostream& operator<<(ostream& os, Mint m) { return os << m.v; }
};
