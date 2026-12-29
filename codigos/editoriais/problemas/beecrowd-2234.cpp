#include <bits/stdc++.h>
using namespace std;

int main() {
    int h, p;
    cin >> h >> p;
    // Divisão real: com dois inteiros, h / p jogaria fora a parte decimal.
    printf("%.2f\n", (double)h / p);
}
