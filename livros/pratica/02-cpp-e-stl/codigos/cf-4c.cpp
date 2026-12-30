// Codeforces 4C (Registration System): se o nome não está no banco,
// OK e ele entra; senão, sugere nome + i com o menor i >= 1 que não está
// no banco, e a sugestão entra no banco. set com todos os nomes e, para
// cada nome pedido, o próximo i a tentar (i só cresce). O(n log n)
// amortizado (comparações de strings de até 32 letras).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    set<string> banco;
    map<string, int> proximo;  // próximo i a tentar para cada nome
    while (n--) {
        string s;
        cin >> s;
        if (!banco.count(s)) {
            banco.insert(s);
            cout << "OK\n";
            continue;
        }
        int& i = proximo[s];       // cria com 0 na primeira vez
        if (i == 0) i = 1;
        while (banco.count(s + to_string(i))) i++;
        string novo = s + to_string(i);
        banco.insert(novo);
        cout << novo << '\n';
        i++;
    }
}
