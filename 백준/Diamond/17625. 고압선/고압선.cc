#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <vector>

using namespace std;
using i64 = long long;

struct Point {
    int x, y;
};

enum class Kind : uint8_t { perpendicular, parallel };

struct Event {
    int dx, dy;  // 고압선의 방향. dx > 0이므로 dy/dx로 정렬할 수 있다.
    uint16_t a, b;
    Kind kind;
};

double clearance(vector<Point> points) {
    const int n = int(points.size());
    sort(points.begin(), points.end(), [](Point a, Point b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    });

    vector<Event> events;
    events.reserve(size_t(n) * (n - 1));
    for (int a = 0; a < n; ++a) {
        for (int b = a + 1; b < n; ++b) {
            int dx = points[b].x - points[a].x;
            int dy = points[b].y - points[a].y;
            auto i = uint16_t(a), j = uint16_t(b);
            if (dx != 0) events.push_back({dx, dy, i, j, Kind::parallel});
            if (dy > 0) events.push_back({dy, -dx, i, j, Kind::perpendicular});
            if (dy < 0) events.push_back({-dy, dx, i, j, Kind::perpendicular});
        }
    }

    sort(events.begin(), events.end(), [](const Event& u, const Event& v) {
        i64 left = i64(u.dy) * v.dx, right = i64(v.dy) * u.dx;
        if (left != right) return left < right;
        if (u.kind != v.kind) return u.kind < v.kind;
        // 같은 직선 위의 점을 인접 교환만으로 뒤집는 순서.
        if (u.a != v.a) return u.a < v.a;
        return u.b < v.b;
    });

    vector<int> order(n), pos(n);
    iota(order.begin(), order.end(), 0);
    iota(pos.begin(), pos.end(), 0);

    // 수직인 고압선은 유한한 기울기 사건에 포함되지 않는다.
    double bestSquared = 0;
    for (int i = 1; i < n; ++i) {
        double gap = points[i].x - points[i - 1].x;
        bestSquared = max(bestSquared, gap * gap);
    }

    for (const Event& e : events) {
        int a = e.a, b = e.b;
        i64 normSquared = i64(e.dx) * e.dx + i64(e.dy) * e.dy;
        if (e.kind == Kind::perpendicular) {
            if (abs(pos[a] - pos[b]) == 1)
                bestSquared = max(bestSquared, double(normSquared));
            continue;
        }

        // 두 점의 투영이 같다. 같은 위치의 바깥 양쪽 간격만 확인한다.
        int left = pos[a], right = pos[b];
        auto separation = [&](int other) -> i64 {
            i64 x = points[other].x - points[a].x;
            i64 y = points[other].y - points[a].y;
            return abs(i64(e.dx) * y - i64(e.dy) * x);
        };
        i64 numerator = 0;
        if (left > 0) numerator = separation(order[left - 1]);
        if (right + 1 < n) numerator = max(numerator, separation(order[right + 1]));
        bestSquared = max(bestSquared, double(numerator) * double(numerator) / double(normSquared));

        swap(order[left], order[right]);
        swap(pos[a], pos[b]);
    }
    return sqrt(bestSquared) / 2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Point> points(n);
    for (Point& p : points) cin >> p.x >> p.y;
    cout << fixed << setprecision(12) << clearance(points) << '\n';
    return 0;
}
