#include "insertion-sort.cpp"
#include "counting-sort.cpp"
int main() {
    mt19937 rng(5);
    for (int t = 0; t < 500; t++) {
        int n = rng() % 50;
        vector<int> v(n);
        for (int& x : v) x = rng() % 30;
        vector<int> r = v, a = v, b = v;
        sort(all(r));
        insertion_sort(a);
        counting_sort(b, 29);
        assert(a == r && b == r);
    }
}
