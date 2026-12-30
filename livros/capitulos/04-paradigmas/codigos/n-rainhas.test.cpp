#include "n-rainhas.cpp"
int main() {
    int esperado[] = {0, 1, 0, 0, 2, 10, 4, 40, 92, 352, 724, 2680};
    for (int n = 1; n <= 11; n++) {
        NRainhas r(n);
        r.resolver(0);
        assert(r.total == esperado[n]);
    }
}
