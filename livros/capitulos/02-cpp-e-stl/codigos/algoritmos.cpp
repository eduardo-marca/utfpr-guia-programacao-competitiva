// Algoritmos da STL mais usados.
struct Aluno {
    string nome;
    int nota;
};

int main() {
    vector<int> v = {5, 2, 8, 2, 9, 1};
    sort(all(v));                                       // 1 2 2 5 8 9
    cout << lower_bound(all(v), 2) - v.begin() << ' '   // 1º índice com >= 2
         << upper_bound(all(v), 2) - v.begin() << ' '   // 1º índice com > 2
         << binary_search(all(v), 7) << '\n';           // 7 está no vetor?
    cout << upper_bound(all(v), 2) - lower_bound(all(v), 2) << '\n';  // nº de 2s
    v.erase(unique(all(v)), v.end());                   // 1 2 5 8 9
    reverse(all(v));                                    // 9 8 5 2 1
    cout << *max_element(all(v)) << ' ' << *min_element(all(v)) << ' '
         << accumulate(all(v), 0LL) << '\n';            // 0LL: soma em ll

    vector<int> p(3);
    iota(all(p), 1);                                    // 1 2 3
    do {
        for (int x : p) cout << x;
        cout << ' ';
    } while (next_permutation(all(p)));                 // todas as permutações
    cout << '\n';

    vector<Aluno> al = {{"bia", 8}, {"ana", 9}, {"caio", 8}};
    sort(all(al), [](const Aluno& a, const Aluno& b) {
        if (a.nota != b.nota) return a.nota > b.nota;   // nota decrescente
        return a.nome < b.nome;                         // empate: nome
    });
    for (auto& a : al) cout << a.nome << ' ';
    cout << '\n';

    vector<int> w = {7, 3, 9, 1, 5};
    nth_element(w.begin(), w.begin() + 2, w.end());     // w[2] = 3º menor
    cout << w[2] << ' ' << count(all(w), 9) << '\n';
}
