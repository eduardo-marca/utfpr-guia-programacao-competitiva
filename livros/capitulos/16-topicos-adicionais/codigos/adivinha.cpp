// Exemplo de problema interativo: o juiz escolhe x em [1, n] e informa
// n. A pergunta "? m" recebe "<" se x < m, ou ">=" caso contrário. A
// resposta é dada com "! x". Busca binária: ceil(log2 n) perguntas.
int main() {
    int n;
    cin >> n;
    int lo = 1, hi = n;                         // invariante: x em [lo, hi]
    while (lo < hi) {
        int m = (lo + hi + 1) / 2;
        cout << "? " << m << endl;              // endl faz o flush
        string r;
        cin >> r;
        if (r == "<") hi = m - 1;
        else lo = m;
    }
    cout << "! " << lo << endl;
}
