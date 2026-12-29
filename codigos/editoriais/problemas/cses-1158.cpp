#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;
    vector<int> preco(n), paginas(n);
    for (int& h : preco) cin >> h;
    for (int& s : paginas) cin >> s;

    // melhor[d]: mais páginas gastando no máximo d
    vector<int> melhor(x + 1, 0);
    for (int i = 0; i < n; i++)
        // De trás para a frente, para usar cada livro só uma vez.
        for (int d = x; d >= preco[i]; d--)
            melhor[d] = max(melhor[d], melhor[d - preco[i]] + paginas[i]);

    cout << melhor[x] << '\n';
}
