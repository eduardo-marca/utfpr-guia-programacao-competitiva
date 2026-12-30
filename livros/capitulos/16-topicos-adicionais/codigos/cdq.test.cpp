#include "cdq.cpp"
int main() {
    mt19937 rng(19);
    for (int t = 0; t < 200; t++) {
        int n = 1 + rng() % 40, C = 1 + rng() % 5;
        vector<array<int, 3>> p(n);
        for (auto& x : p) x = {(int)(rng() % 5), (int)(rng() % 5), (int)(rng() % C)};
        vi res = dominancia3d(p, C);
        for (int i = 0; i < n; i++) {
            int e = 0;
            for (int j = 0; j < n; j++)
                e += j != i && p[j][0] <= p[i][0] && p[j][1] <= p[i][1] && p[j][2] <= p[i][2];
            assert(res[i] == e);
        }
    }
}
