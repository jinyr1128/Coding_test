#include <algorithm>
#include <map>
#include <utility>
#include <vector>

using std::vector;

namespace {

struct List {
    int first = -1, last = -1;
    bool empty() const { return first == -1; }
};

struct Passage {
    int to, next;
};

class Search {
    vector<int> parent;
    vector<Passage> passages;
    vector<List> ready;
    // 색이 없으면 정보가 없다. 빈 목록은 열쇠 보유, 나머지는 잠긴 통로 목록이다.
    vector<std::map<int, List>> colors;

    void append(List& a, List b) {
        if (b.empty()) return;
        if (a.empty()) a = b;
        else {
            passages[a.last].next = b.first;
            a.last = b.last;
        }
    }

    int root(int v) {
        while (parent[v] >= 0) {
            int p = parent[v];
            if (parent[p] >= 0) parent[v] = parent[p];
            v = p;
        }
        return v;
    }

    int join(int a, int b) {
        if (parent[a] > parent[b]) std::swap(a, b);
        parent[a] += parent[b];
        parent[b] = a;
        append(ready[a], ready[b]);
        for (const auto& [color, incoming] : colors[b]) {
            auto [it, inserted] = colors[a].try_emplace(color, incoming);
            if (inserted) continue;
            List& current = it->second;
            if (current.empty()) {
                append(ready[a], incoming);
            } else if (incoming.empty()) {
                append(ready[a], current);
                current = {};
            } else {
                append(current, incoming);
            }
        }
        colors[b].clear();
        return a;
    }

    int nextOutside(int a) {
        List& list = ready[a];
        while (!list.empty()) {
            int e = list.first;
            list.first = passages[e].next;
            if (list.empty()) list.last = -1;
            int b = root(passages[e].to);
            if (a != b) return b;
        }
        return -1;
    }

public:
    Search(const vector<int>& keys, const vector<int>& u, const vector<int>& v,
           const vector<int>& c)
        : parent(keys.size(), -1), ready(keys.size()), colors(keys.size()) {
        passages.reserve(2 * c.size());
        for (int i = 0; i < int(keys.size()); ++i) colors[i].try_emplace(keys[i]);
        auto add = [&](int from, int to, int color) {
            List& list = keys[from] == color ? ready[from] : colors[from][color];
            int e = int(passages.size());
            passages.push_back({to, -1});
            append(list, {e, e});
        };
        for (int i = 0; i < int(c.size()); ++i) {
            add(u[i], v[i], c[i]);
            add(v[i], u[i], c[i]);
        }
    }

    vector<int> minimumStarts() {
        const int n = int(parent.size());
        vector<int> path, position(n, -1);
        vector<char> done(n), closed(n);
        int best = n;
        for (int v = 0; v < n; ++v) {
            int a = root(v);
            if (done[a]) continue;
            position[a] = 0;
            path.push_back(a);
            while (true) {
                a = path.back();
                int b = nextOutside(a);
                if (b == -1) {
                    closed[a] = true;
                    best = std::min(best, -parent[a]);
                    break;
                }
                if (done[b]) break;
                if (position[b] == -1) {
                    position[b] = int(path.size());
                    path.push_back(b);
                } else {
                    // 경로에서 b부터 끝까지가 서로 도달 가능한 순환이다.
                    int begin = position[b];
                    int merged = path.back();
                    for (int i = int(path.size()) - 1; i > begin; --i)
                        merged = join(merged, path[i - 1]);
                    for (int i = begin; i < int(path.size()); ++i)
                        position[path[i]] = -1;
                    path.resize(begin);
                    position[merged] = begin;
                    path.push_back(merged);
                }
            }
            for (int x : path) {
                done[x] = true;
                position[x] = -1;
            }
            path.clear();
        }
        vector<int> answer(n);
        for (int i = 0; i < n; ++i) {
            int a = root(i);
            answer[i] = closed[a] && -parent[a] == best;
        }
        return answer;
    }
};

}  // namespace

vector<int> find_reachable(vector<int> r, vector<int> u, vector<int> v, vector<int> c) {
    // 첫 통로를 열 수 없는 방이 하나라도 있으면 최솟값은 1이다.
    vector<int> alone(r.size(), 1);
    for (int i = 0; i < int(c.size()); ++i) {
        if (c[i] == r[u[i]]) alone[u[i]] = 0;
        if (c[i] == r[v[i]]) alone[v[i]] = 0;
    }
    if (std::find(alone.begin(), alone.end(), 1) != alone.end()) return alone;
    return Search(r, u, v, c).minimumStarts();
}
