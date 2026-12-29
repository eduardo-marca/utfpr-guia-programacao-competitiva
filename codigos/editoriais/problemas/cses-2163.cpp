#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

// set que também acha o elemento de uma posição
typedef tree<int, null_type, less<int>, rb_tree_tag,
             tree_order_statistics_node_update> ordered_set;

int main() {
    int n, k;
    cin >> n >> k;
    ordered_set roda;
    for (int i = 1; i <= n; i++) roda.insert(i);

    long long pos = 0;  // de quem é a vez, contando a partir de 0
    while (!roda.empty()) {
        pos = (pos + k) % (long long)roda.size();  // pula k crianças
        auto it = roda.find_by_order(pos);
        cout << *it << ' ';
        roda.erase(it);  // a próxima passa a ocupar a posição pos
    }
    cout << '\n';
}
