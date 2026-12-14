#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

struct Menu {
    int lunch, dinner;
};

using Choice = pair<int, int>;  // 가격, 정렬된 메뉴 번호

struct Node {
    int count = 0;
    Choice lunchMax{0, -1};
    Choice dinnerMax{0, -1};
};

class MenuTree {
    int base = 1;
    vector<Node> tree;

    void pull(int u) {
        const Node& left = tree[2 * u];
        const Node& right = tree[2 * u + 1];
        tree[u] = {left.count + right.count,
                   max(left.lunchMax, right.lunchMax),
                   max(left.dinnerMax, right.dinnerMax)};
    }

    void erase(int index) {
        int u = base + index;
        tree[u] = Node{};
        for (u /= 2; u > 0; u /= 2) pull(u);
    }

public:
    explicit MenuTree(const vector<Menu>& menus) {
        int size = static_cast<int>(menus.size());
        while (base < size) base *= 2;
        tree.resize(2 * base);
        for (int i = 0; i < size; ++i)
            tree[base + i] = {1, {menus[i].lunch, i}, {menus[i].dinner, i}};
        for (int u = base - 1; u >= 1; --u) pull(u);
    }

    // 남은 메뉴 중 rank번째가 경계다. 이 메뉴를 포함해 양쪽 최댓값을 구한다.
    long long removeMeal(int rank, bool removeLunch) {
        Choice leftMax{0, -1}, rightMax{0, -1};
        int u = 1;
        while (u < base) {
            int left = 2 * u, right = left + 1;
            if (rank <= tree[left].count) {
                rightMax = max(rightMax, tree[right].dinnerMax);
                u = left;
            } else {
                leftMax = max(leftMax, tree[left].lunchMax);
                rank -= tree[left].count;
                u = right;
            }
        }
        const int lunch = tree[u].lunchMax.first;
        const int dinner = tree[u].dinnerMax.first;
        leftMax = max(leftMax, tree[u].lunchMax);
        rightMax = max(rightMax, tree[u].dinnerMax);

        // 경계 메뉴 자체를 빼는 경우를 기준으로, 다른 메뉴를 뺄 때의 추가 절약액.
        int leftGain = leftMax.first - lunch;
        int rightGain = rightMax.first - dinner;
        erase(leftGain >= rightGain ? leftMax.second : rightMax.second);
        long long originalPrice = removeLunch ? lunch : dinner;
        return originalPrice + max(leftGain, rightGain);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Menu> menus(2 * n);
    for (Menu& menu : menus) cin >> menu.lunch >> menu.dinner;
    sort(menus.begin(), menus.end(), [](const Menu& a, const Menu& b) {
        return a.lunch - a.dinner < b.lunch - b.dinner;
    });

    long long total = 0;
    for (int i = 0; i < n; ++i)
        total += static_cast<long long>(menus[i].lunch) + menus[n + i].dinner;

    MenuTree tree(menus);
    vector<long long> answer(n + 1);
    answer[n] = total;
    for (int days = n; days > 1; --days) {
        // (days, days) -> (days-1, days) -> (days-1, days-1)
        // 첫 단계의 마지막 점심과 다음 단계의 첫 저녁은 모두 days번째다.
        total -= tree.removeMeal(days, true);
        total -= tree.removeMeal(days, false);
        answer[days - 1] = total;
    }
    for (int days = 1; days <= n; ++days)
        cout << answer[days] << '\n';
}
