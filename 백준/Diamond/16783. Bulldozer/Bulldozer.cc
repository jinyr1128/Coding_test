#include <algorithm>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;
using Sum = long long;

struct Point {
    int x, y, weight;
};

struct Event {
    int dx, dy;
    uint16_t a, b;
};

bool sameSlope(const Event& a, const Event& b) {
    return Sum(a.dy) * b.dx == Sum(b.dy) * a.dx;
}

struct Node {
    Sum low, high, best;
};

Node mergeNodes(const Node& left, const Node& right) {
    return {min(left.low, right.low), max(left.high, right.high),
            max({left.best, right.best, right.high - left.low})};
}

// P[j] - P[i] (i <= j)의 최댓값을 관리한다.
class PrefixTree {
    int size = 1;
    vector<Node> tree;

public:
    explicit PrefixTree(const vector<Point>& points) {
        int n = int(points.size());
        while (size < n + 1) size *= 2;
        tree.resize(2 * size);
        Sum prefix = 0;
        for (int i = 0; i < size; ++i) {
            if (i > 0 && i <= n) prefix += points[i - 1].weight;
            tree[size + i] = {prefix, prefix, 0};
        }
        for (int i = size - 1; i > 0; --i)
            tree[i] = mergeNodes(tree[2 * i], tree[2 * i + 1]);
    }

    void add(int index, Sum delta) {
        if (delta == 0) return;
        int i = size + index;
        tree[i].low += delta;
        tree[i].high += delta;
        for (i /= 2; i > 0; i /= 2)
            tree[i] = mergeNodes(tree[2 * i], tree[2 * i + 1]);
    }

    Sum best() const { return tree[1].best; }
};

Sum solve(vector<Point> points) {
    sort(points.begin(), points.end(), [](const Point& a, const Point& b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    });

    int n = int(points.size());
    PrefixTree tree(points);
    Sum answer = tree.best(), allGold = 0;
    for (const Point& p : points) allGold += max(0, p.weight);
    if (answer == allGold) return answer;

    vector<Event> events;
    events.reserve(n * (n - 1) / 2);
    for (int a = 0; a < n; ++a) {
        for (int b = a + 1; b < n; ++b) {
            int dx = points[b].x - points[a].x;
            if (dx == 0) continue;
            events.push_back({dx, points[b].y - points[a].y,
                              uint16_t(a), uint16_t(b)});
        }
    }
    sort(events.begin(), events.end(), [](const Event& u, const Event& v) {
        Sum lhs = Sum(u.dy) * v.dx, rhs = Sum(v.dy) * u.dx;
        if (lhs != rhs) return lhs < rhs;
        return u.a != v.a ? u.a < v.a : u.b < v.b;
    });

    vector<int> pos(n);
    for (int i = 0; i < n; ++i) pos[i] = i;
    for (size_t i = 0; i < events.size(); ++i) {
        int a = events[i].a, b = events[i].b;
        // 이 순서에서는 b가 a 바로 오른쪽에 있다. 가운데 경계의 누적합만 바뀐다.
        tree.add(pos[a] + 1, Sum(points[b].weight) - points[a].weight);
        swap(pos[a], pos[b]);

        // 동시에 일어나는 교환을 모두 적용해야 실제 투영 순서가 된다.
        if (i + 1 == events.size() || !sameSlope(events[i], events[i + 1])) {
            answer = max(answer, tree.best());
            if (answer == allGold) break;
        }
    }
    return answer;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Point> points(n);
    for (Point& p : points) cin >> p.x >> p.y >> p.weight;
    cout << solve(std::move(points)) << '\n';
    return 0;
}
