// Confere o exercício de papel "papel-matriz".
// Cole aqui as matrizes da apostila (matriz.cpp):
#include "capitulos/12-matrizes-e-polinomios/codigos/matriz.cpp"

int main() {
    // f(n) = f(n-1) + 2 f(n-2) + 3, f(0) = 0, f(1) = 1
    vll f = {0, 1};
    for (int n = 2; n <= 10; n++) f.push_back(f[n - 1] + 2 * f[n - 2] + 3);
    assert(f[2] == 4 && f[3] == 9 && f[4] == 20 && f[5] == 41);
    // estado (f(n), f(n-1), 1); matriz [[1, 2, 3], [1, 0, 0], [0, 0, 1]]
    Mat T = {{1, 2, 3}, {1, 0, 0}, {0, 0, 1}};
    for (int n = 1; n <= 10; n++) {
        Mat P = pot(T, n - 1);
        ll v = (P[0][0] * f[1] + P[0][1] * f[0] + P[0][2]) % MODM;
        assert(v == f[n]);
    }
    // (c) 2x2 x 2x2: 8 multiplicações; 3x3: 27; potência 1e18: ~60
    //     quadrados + ~60 produtos
    assert(64 - __builtin_clzll(1000000000000000000LL) == 60);
}
