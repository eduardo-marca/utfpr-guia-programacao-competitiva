#include "mint.cpp"
#include "inverso.cpp"
int main() {
    mt19937_64 rng(113);
    for (int t = 0; t < 100000; t++) {
        ll a = (ll)(rng() % 4000000000ULL) - 2000000000, b = (ll)(rng() % 4000000000ULL) - 2000000000;
        Mint x = a, y = b;
        ll ra = ((a % MOD) + MOD) % MOD, rb = ((b % MOD) + MOD) % MOD;
        assert((x + y).v == (ra + rb) % MOD);
        assert((x - y).v == ((ra - rb) % MOD + MOD) % MOD);
        assert((x * y).v == (ll)((__int128)ra * rb % MOD));
        if (rb != 0) assert((x / y * y) == x);
        Mint z = x; z += y; z -= y; z *= y; z /= (rb ? y : Mint(1));
        if (rb) assert(z == x);
        ll e = rng() % 50;
        Mint p = 1;
        for (int i = 0; i < e; i++) p *= x;
        assert(x.pow(e) == p);
        ll m = 2 + rng() % 100000, c = rng() % 100000;
        ll inv = inverso(c, m);
        if (gcd(c, m) == 1) assert(inv >= 0 && inv < m && (__int128)c * inv % m == 1);
        else assert(inv == -1);
    }
    vll iv = inversos_ate(100000, MOD);
    for (int i = 1; i <= 100000; i++) assert(iv[i] == Mint(i).inv().v && iv[i] == inverso(i, MOD));
    assert(inverso(3, 7) == 5 && inverso(-1, 5) == 4);
    stringstream ss; ss << Mint(-1); assert(ss.str() == "1000000006");
}
