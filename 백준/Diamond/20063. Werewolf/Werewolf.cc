#include <algorithm>
#include <utility>
#include <vector>

using std::vector;

namespace {

struct Interval {
    int first, last;
};

struct SweepResult {
    vector<int> position;
    vector<Interval> trips;
};

// 각 연결 요소의 도시를 하나의 연결 리스트로 이어 둔다.
class Components {
    vector<int> parent, first, last, next;

public:
    explicit Components(int n) : parent(n, -1), first(n), last(n), next(n, -1) {
        for (int i = 0; i < n; ++i) first[i] = last[i] = i;
    }

    int find(int city) {
        int root = city;
        while (parent[root] >= 0) root = parent[root];
        while (city != root) {
            int up = parent[city];
            parent[city] = root;
            city = up;
        }
        return root;
    }

    void join(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (parent[a] > parent[b]) std::swap(a, b);
        next[last[a]] = first[b];
        last[a] = last[b];
        parent[a] += parent[b];
        parent[b] = a;
    }

    Interval endpoints(int city) {
        int root = find(city);
        return {first[root], last[root]};
    }

    vector<int> positions() {
        vector<int> result(parent.size());
        int index = 0;
        for (int v = first[find(0)]; v != -1; v = next[v])
            result[v] = index++;
        return result;
    }
};

SweepResult sweep(const vector<vector<int>>& roads, const vector<int>& start,
                  const vector<int>& limit, bool descending) {
    const int n = int(roads.size()), q = int(start.size());
    vector<int> head(n, -1), nextTrip(q);
    for (int i = 0; i < q; ++i) {
        nextTrip[i] = head[limit[i]];
        head[limit[i]] = i;
    }

    Components components(n);
    vector<Interval> trips(q);
    for (int step = 0; step < n; ++step) {
        int v = descending ? n - 1 - step : step;
        for (int u : roads[v])
            if (descending ? u > v : u < v) components.join(v, u);
        for (int i = head[v]; i != -1; i = nextTrip[i])
            trips[i] = components.endpoints(start[i]);
    }

    auto position = components.positions();
    for (auto& t : trips) t = {position[t.first], position[t.last]};
    return {std::move(position), std::move(trips)};
}

class RangeMax {
    int base = 1;
    vector<int> tree;

public:
    explicit RangeMax(int n) {
        while (base < n) base *= 2;
        tree.assign(2 * base, -1);
    }

    // value는 증가하는 순서로 들어오므로 갱신 경로의 새 최댓값이다.
    void insert(int index, int value) {
        for (int i = base + index; i > 0; i /= 2) tree[i] = value;
    }

    int query(int left, int right) const {
        int best = -1;
        for (left += base, right += base + 1; left < right; left /= 2, right /= 2) {
            if (left & 1) best = std::max(best, tree[left++]);
            if (right & 1) best = std::max(best, tree[--right]);
        }
        return best;
    }
};

}  // namespace

vector<int> check_validity(int N, vector<int> X, vector<int> Y, vector<int> S,
                           vector<int> E, vector<int> L, vector<int> R) {
    vector<vector<int>> roads(N);
    for (int i = 0; i < int(X.size()); ++i) {
        roads[X[i]].push_back(Y[i]);
        roads[Y[i]].push_back(X[i]);
    }
    auto human = sweep(roads, S, L, true);
    auto wolf = sweep(roads, E, R, false);

    vector<int> wolfAt(N);
    for (int v = 0; v < N; ++v) wolfAt[human.position[v]] = wolf.position[v];

    const int q = int(S.size());
    vector<int> head(N, -1), nextTrip(q), answer(q);
    for (int i = 0; i < q; ++i) {
        int end = human.trips[i].last;
        nextTrip[i] = head[end];
        head[end] = i;
    }

    RangeMax seen(N);
    for (int x = 0; x < N; ++x) {
        seen.insert(wolfAt[x], x);
        for (int i = head[x]; i != -1; i = nextTrip[i]) {
            int latest = seen.query(wolf.trips[i].first, wolf.trips[i].last);
            answer[i] = (latest >= human.trips[i].first);
        }
    }
    return answer;
}
