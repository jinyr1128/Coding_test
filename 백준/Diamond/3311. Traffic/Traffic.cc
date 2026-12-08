#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

// 정점별 첫 간선과 각 간선의 다음 간선을 배열로 보관한다.
struct Graph {
    struct Edge { int to, next; };
    vector<int> head;
    vector<Edge> edges;

    Graph(int n, int capacity) : head(n, -1) { edges.reserve(capacity); }

    void add(int u, int v) {
        edges.push_back({v, head[u]});
        head[u] = static_cast<int>(edges.size()) - 1;
    }
};

// 이미 표시된 정점의 선행 정점들도 이전 탐색에서 전부 처리되었다.
vector<int> extremeRanks(const Graph& rev, const vector<pair<int,int>>& east,
                         bool lowestFirst) {
    vector<int> rank(rev.head.size(), -1), stack;
    int k = static_cast<int>(east.size());
    for (int step = 0; step < k; ++step) {
        int r = lowestFirst ? step : k - 1 - step;
        int start = east[r].second;
        if (rank[start] != -1) continue;
        rank[start] = r;
        stack.push_back(start);
        while (!stack.empty()) {
            int u = stack.back();
            stack.pop_back();
            for (int i = rev.head[u]; i != -1; i = rev.edges[i].next) {
                int v = rev.edges[i].to;
                if (rank[v] != -1) continue;
                rank[v] = r;
                stack.push_back(v);
            }
        }
    }
    return rank;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, A, B;
    cin >> n >> m >> A >> B;
    vector<pair<int,int>> west, east;
    for (int i = 0; i < n; ++i) {
        int x, y;
        cin >> x >> y;
        if (x == 0) west.emplace_back(y, i);
        if (x == A) east.emplace_back(y, i);
    }

    Graph g(n, 2 * m), rev(n, 2 * m);
    auto add = [&](int u, int v) { g.add(u, v); rev.add(v, u); };
    for (int i = 0; i < m; ++i) {
        int u, v, type;
        cin >> u >> v >> type;
        add(--u, --v);
        if (type == 2) add(v, u);
    }

    vector<char> seen(n, false);
    vector<int> queue;
    queue.reserve(n);
    for (auto [y, u] : west) {
        seen[u] = true;
        queue.push_back(u);
    }
    for (size_t j = 0; j < queue.size(); ++j) {
        int u = queue[j];
        for (int i = g.head[u]; i != -1; i = g.edges[i].next) {
            int v = g.edges[i].to;
            if (!seen[v]) {
                seen[v] = true;
                queue.push_back(v);
            }
        }
    }

    east.erase(remove_if(east.begin(), east.end(),
                         [&](const auto& p) { return !seen[p.second]; }), east.end());
    sort(east.begin(), east.end());
    sort(west.rbegin(), west.rend());
    auto lo = extremeRanks(rev, east, true);
    auto hi = extremeRanks(rev, east, false);

    for (auto [y, u] : west)
        cout << (lo[u] < 0 ? 0 : hi[u] - lo[u] + 1) << '\n';
}
