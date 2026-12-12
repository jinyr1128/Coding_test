#include <algorithm>
#include <iostream>
#include <vector>

constexpr int MOD = 1999;

int residue(long long value) {
    int r = static_cast<int>(value % MOD);
    return r < 0 ? r + MOD : r;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long long m;
    std::cin >> n >> m;

    // initial[w]는 폭 w를 채우는 방법의 수이다.
    std::vector<int> initial(n + 1, 1);
    for (int w = 2; w <= n; ++w)
        initial[w] = 2 * initial[w - 1] % MOD;
    const int c = initial[n];                  // 2^(n-1)
    initial[n] = residue(2 * c - 1);           // 폭 N에서는 가로 배치도 가능하다.
    if (m <= n) {
        std::cout << initial[m] << '\n';
        return 0;
    }

    // x^M을 x^(n+1) = 2x^n + (c-1)x - c 로 줄인다.
    std::vector<int> coeff(n + 1, 0);
    std::vector<long long> product(2 * n + 2);
    coeff[1] = 1;
    long long bit = 1;
    while (bit <= m / 2) bit *= 2;

    for (bit /= 2; bit > 0; bit /= 2) {
        std::fill(product.begin(), product.end(), 0LL);
        // 다음 비트가 1이면 제곱한 다항식에 x를 한 번 더 곱한다.
        const int shift = (m & bit) ? 1 : 0;
        for (int i = 0; i <= n; ++i) {
            const long long a = coeff[i];
            if (a == 0) continue;
            product[2 * i + shift] += a * a;
            for (int j = 0; j < i; ++j)
                product[i + j + shift] += 2 * a * coeff[j];
        }

        for (int d = 2 * n + shift; d > n; --d) {
            const long long a = residue(product[d]);
            product[d - 1] += 2 * a;
            product[d - n] += (c - 1) * a;
            product[d - n - 1] -= c * a;
        }
        for (int i = 0; i <= n; ++i)
            coeff[i] = residue(product[i]);
    }

    long long answer = 0;
    for (int i = 0; i <= n; ++i)
        answer += static_cast<long long>(coeff[i]) * initial[i];
    std::cout << answer % MOD << '\n';
}
