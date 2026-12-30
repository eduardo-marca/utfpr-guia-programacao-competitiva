#include "soma-maxima.cpp"
int main() {
    mt19937 rng(3);
    for (int t = 0; t < 2000; t++) {
        int n = 1 + rng() % 12;
        vll a(n);
        for (ll& x : a) x = (ll)(rng() % 21) - 10;
        ll r = soma_maxima_cubica(a);
        assert(soma_maxima_quadratica(a) == r && kadane(a) == r);
    }
    assert(kadane({-1, 2, 4, -3, 5, 2, -5, 2}) == 10);
    assert(kadane({-5, -2, -8}) == -2);
}
