// Compara com uma BFS de n até 0 (caminho mínimo, sem a DP).
#include "scripts/teste_solucao.hpp"
#include "cses-1637.cpp"
#undef main

int main() {
    for (int n = 1; n <= 400; n++) {
        map<int, int> dist{{n, 0}};
        queue<int> q;
        q.push(n);
        while (!dist.count(0)) {
            int x = q.front();
            q.pop();
            for (char c : to_string(x))
                if (c != '0' && !dist.count(x - (c - '0'))) {
                    dist[x - (c - '0')] = dist[x] + 1;
                    q.push(x - (c - '0'));
                }
        }
        assert(roda(to_string(n) + "\n") == to_string(dist[0]) + "\n");
    }
}
