#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    vector<int> t;
    Fenwick(int n) : t(n + 1, 0) {}
    void soma(int i) {  // mais um elemento na posição i
        for (; i < (int)t.size(); i += i & -i) t[i]++;
    }
    int ate(int i) {  // quantos nas posições de 1 a i
        int s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<array<int, 3>> r(n);  // {início, -fim, índice}
    vector<int> fins(n);
    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;
        r[i] = {x, -y, i};
        fins[i] = y;
    }
    sort(r.begin(), r.end());
    sort(fins.begin(), fins.end());
    auto posicao = [&](int fim) {  // comprime o fim para 1..n
        return lower_bound(fins.begin(), fins.end(), fim)
               - fins.begin() + 1;
    };

    vector<int> contem(n), contido(n);
    Fenwick antes(n), depois(n);
    for (int i = 0; i < n; i++) {  // anteriores com fim maior ou igual
        int p = posicao(-r[i][1]);
        contido[r[i][2]] = i - antes.ate(p - 1);
        antes.soma(p);
    }
    for (int i = n - 1; i >= 0; i--) {  // seguintes com fim menor ou igual
        int p = posicao(-r[i][1]);
        contem[r[i][2]] = depois.ate(p);
        depois.soma(p);
    }
    for (int v : contem) cout << v << ' ';
    cout << '\n';
    for (int v : contido) cout << v << ' ';
    cout << '\n';
}
