// CSES 2162 (Josephus Problem I): crianças 1..n em roda; a partir da 1,
// uma é pulada e a seguinte sai, até não sobrar ninguém. Ordem de saída.
// Fila: passa a da frente para o fim e tira a seguinte. O(n).
int main() {
    int n;
    cin >> n;
    deque<int> q(n);
    iota(all(q), 1);
    vi saida;
    while (!q.empty()) {
        q.push_back(q.front()), q.pop_front();      // pula uma
        saida.push_back(q.front()), q.pop_front();  // tira a seguinte
    }
    for (int i = 0; i < n; i++) cout << saida[i] << " \n"[i == n - 1];
}
