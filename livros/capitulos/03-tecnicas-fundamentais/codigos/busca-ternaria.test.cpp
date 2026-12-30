#include "busca-ternaria.cpp"
int main() {
    double x = ternaria_real(-10, 10, [](double t) { return -(t - 1.5) * (t - 1.5) + 3; });
    assert(fabs(x - 1.5) < 1e-6);
    double y = ternaria_real(0, 3, [](double t) { return sin(t); });
    assert(fabs(y - acos(-1.0) / 2) < 1e-6);
    mt19937 rng(23);
    for (int t = 0; t < 3000; t++) {
        ll lo = (ll)(rng() % 50) - 25, hi = lo + rng() % 40;
        ll c = lo + (ll)(rng() % (hi - lo + 1));
        ll a = 1 + rng() % 5, b = 1 + rng() % 5;   // inclinações diferentes
        auto f = [&](ll v) { return v <= c ? a * (v - c) : -b * (v - c); };
        assert(ternaria_inteira(lo, hi, f) == c);
    }
}
