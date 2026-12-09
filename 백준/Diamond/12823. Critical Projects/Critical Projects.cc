#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

class Input {
    char buf[1 << 16];
    int pos = 0, len = 0;
    int get() {
        if (pos == len) {
            len = static_cast<int>(std::fread(buf, 1, sizeof buf, stdin));
            pos = 0;
            if (!len) return -1;
        }
        return buf[pos++];
    }
public:
    int number() {
        int c = get();
        while (c >= 0 && c <= ' ') c = get();
        int x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + c - '0';
            c = get();
        }
        return x;
    }
};

int main() {
    Input in;
    const int n = in.number(), m = in.number();
    std::vector<int> start(n + 2), to(m), indegree(n + 1);
    {
        std::vector<int> src(m), dst(m);
        for (int e = 0; e < m; ++e) {
            src[e] = in.number();
            dst[e] = in.number();
            ++start[src[e] + 1];
            ++indegree[dst[e]];
        }
        for (int u = 1; u <= n; ++u) start[u + 1] += start[u];
        auto next = start;
        for (int e = 0; e < m; ++e) to[next[src[e]]++] = dst[e];
    }

    // order는 위상 순서인 동시에 아직 처리하지 않은 정점들의 큐다.
    std::vector<int> order;
    order.reserve(n);
    for (int u = 1; u <= n; ++u)
        if (indegree[u] == 0) order.push_back(u);

    std::vector<int> rank(n + 1);
    std::vector<char> critical(n + 1);
    for (int i = 0; i < n; ++i) {
        const int u = order[i];
        rank[u] = i;
        // 남은 그래프의 유일한 시작점이면 그 안의 모든 정점에 도달한다.
        critical[u] = static_cast<int>(order.size()) == i + 1;
        for (int e = start[u]; e < start[u + 1]; ++e)
            if (--indegree[to[e]] == 0) order.push_back(to[e]);
    }

    int required = -1, count = 0;
    for (int i = 0; i < n; ++i) {
        const int u = order[i];
        // 이전 정점마다 i 이내에 후속 정점이 있어야 u가 유일한 종점이다.
        if (required > i) critical[u] = false;
        count += critical[u];

        int first = n;  // 후속 정점이 없으면 이후 어떤 구간에서도 종점으로 남는다.
        for (int e = start[u]; e < start[u + 1]; ++e)
            first = std::min(first, rank[to[e]]);
        required = std::max(required, first);
    }

    std::string out = std::to_string(count) + '\n';
    bool space = false;
    for (int u = 1; u <= n; ++u) {
        if (!critical[u]) continue;
        if (space) out += ' ';
        out += std::to_string(u);
        space = true;
    }
    if (count) out += '\n';
    std::fwrite(out.data(), 1, out.size(), stdout);
}
