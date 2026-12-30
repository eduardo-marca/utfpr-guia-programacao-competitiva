#include "sparse-table.cpp"
int main() {
    mt19937 rng(53);
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 40;
        vll a(n);
        for (ll& v : a) v = (ll)(rng() % 100) - 50;
        SparseTable st(a);
        for (int l = 0; l < n; l++)
            for (int r = l; r < n; r++)
                assert(st.query(l, r) == *min_element(a.begin() + l, a.begin() + r + 1));
    }
}
