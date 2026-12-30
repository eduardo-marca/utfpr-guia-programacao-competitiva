#include "divisao.cpp"
int main() {
    for (ll a = -50; a <= 50; a++)
        for (ll b = -12; b <= 12; b++) {
            if (b == 0) continue;
            assert(div_baixo(a, b) == (ll)floorl((long double)a / b));
            assert(div_cima(a, b) == (ll)ceill((long double)a / b));
            if (b > 0) {
                ll r = mod_pos(a, b);
                assert(0 <= r && r < b && (a - r) % b == 0);
            }
        }
    assert(-7 / 2 == -3 && -7 % 2 == -1);
    assert(div_baixo(-7, 2) == -4 && div_cima(7, 2) == 4 && mod_pos(-7, 3) == 2);
}
