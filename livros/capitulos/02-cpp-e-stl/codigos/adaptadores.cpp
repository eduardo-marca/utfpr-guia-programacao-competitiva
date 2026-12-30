// stack, queue e priority_queue.
int main() {
    stack<int> st;                 // último a entrar, primeiro a sair
    st.push(1), st.push(2), st.push(3);
    st.pop();
    cout << st.top() << ' ' << sz(st) << '\n';

    queue<int> q;                  // primeiro a entrar, primeiro a sair
    q.push(1), q.push(2), q.push(3);
    q.pop();
    cout << q.front() << ' ' << q.back() << '\n';

    priority_queue<int> pq;        // MAIOR elemento no topo
    for (int x : {5, 1, 8, 3}) pq.push(x);
    cout << pq.top() << '\n';

    priority_queue<int, vector<int>, greater<int>> mn;  // MENOR no topo
    for (int x : {5, 1, 8, 3}) mn.push(x);
    while (!mn.empty()) {
        cout << mn.top() << ' ';
        mn.pop();
    }
    cout << '\n';

    // Pares são comparados pelo primeiro elemento e depois pelo segundo
    priority_queue<pii, vector<pii>, greater<pii>> pq2;
    pq2.push({3, 1}), pq2.push({1, 7}), pq2.push({1, 2});
    cout << pq2.top().first << ' ' << pq2.top().second << '\n';

    // Comparador próprio: cmp(a, b) == true significa "a sai depois de b"
    auto cmp = [](const string& a, const string& b) { return sz(a) > sz(b); };
    priority_queue<string, vector<string>, decltype(cmp)> pqs(cmp);
    for (string s : {"abc", "a", "ab"}) pqs.push(s);
    cout << pqs.top() << '\n';     // a menor string sai primeiro
}
