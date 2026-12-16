#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::pair<int, int>> endpoints(2 * n);
    for (auto& [x, y] : endpoints)
        std::cin >> x >> y;

    // 한 점을 관통하는 울타리는 차수에 2를 더하므로 끝점만 세면 된다.
    std::sort(endpoints.begin(), endpoints.end());
    for (int i = 0; i < 2 * n; i += 2) {
        if (endpoints[i] != endpoints[i + 1]) {
            std::cout << "yes\n";
            return 0;
        }
    }
    std::cout << "no\n";
}
