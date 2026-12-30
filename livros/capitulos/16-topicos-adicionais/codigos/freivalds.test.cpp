#include "freivalds.cpp"
int main() {
    mt19937 g(317);
    for (int t = 0; t < 200; t++) {
        int n = 1 + g() % 8;
        ll p = 1e9 + 7;
        vector<vll> A(n, vll(n)), B = A, C(n, vll(n, 0));
        for (auto& r : A) for (auto& v : r) v = g() % 5;
        for (auto& r : B) for (auto& v : r) v = g() % 5;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) for (int k = 0; k < n; k++) C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % p;
        assert(freivalds(A, B, C, p));
        C[g() % n][g() % n] += 1 + g() % 3;
        assert(!freivalds(A, B, C, p));
    }
}
