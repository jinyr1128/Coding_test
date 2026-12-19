#include <bits/stdc++.h>
using namespace std;

int N, E;
vector<string> g;
vector<int> mt, dist_;
const int INF = INT_MAX;
const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};

bool ok(int r, int c) { return r >= 0 && r < N && c >= 0 && c < E && g[r][c] == '.'; }

// 칸 u의 이웃 칸 번호 목록
inline int nbrs(int u, int out[4]) {
    int r = u / E, c = u % E, k = 0;
    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];
        if (ok(nr, nc)) out[k++] = nr * E + nc;
    }
    return k;
}

vector<int> L; // 왼쪽 그룹((i+j) 짝수 칸)

bool bfs() {
    queue<int> q;
    bool found = false;
    for (int u : L) {
        if (mt[u] == -1) { dist_[u] = 0; q.push(u); }
        else dist_[u] = INF;
    }
    int nb[4];
    while (!q.empty()) {
        int u = q.front(); q.pop();
        int k = nbrs(u, nb);
        for (int i = 0; i < k; i++) {
            int w = mt[nb[i]];
            if (w == -1) found = true;
            else if (dist_[w] == INF) { dist_[w] = dist_[u] + 1; q.push(w); }
        }
    }
    return found;
}

bool dfs(int u) {
    int nb[4];
    int k = nbrs(u, nb);
    for (int i = 0; i < k; i++) {
        int v = nb[i], w = mt[v];
        if (w == -1 || (dist_[w] == dist_[u] + 1 && dfs(w))) {
            mt[u] = v; mt[v] = u;
            return true;
        }
    }
    dist_[u] = INF;
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> N >> E && (N || E)) {
        g.assign(N, "");
        for (auto &s : g) cin >> s;
        int V = N * E;
        mt.assign(V, -1);
        dist_.assign(V, INF);
        L.clear();
        for (int r = 0; r < N; r++)
            for (int c = 0; c < E; c++)
                if (g[r][c] == '.' && (r + c) % 2 == 0) L.push_back(r * E + c);

        // 1) 최대 매칭 (Hopcroft-Karp)
        while (bfs())
            for (int u : L)
                if (mt[u] == -1) dfs(u);

        // 2) 짝 없는 칸에서 "이웃 → 그 이웃의 짝"으로 이어지는 칸 = 짝을 빼앗길 수 있는 칸 → Bob 승
        vector<char> bob(V, 0);
        queue<int> q;
        for (int r = 0; r < N; r++)
            for (int c = 0; c < E; c++) {
                int u = r * E + c;
                if (g[r][c] == '.' && mt[u] == -1) { bob[u] = 1; q.push(u); }
            }
        int nb[4];
        while (!q.empty()) {
            int x = q.front(); q.pop();
            int k = nbrs(x, nb);
            for (int i = 0; i < k; i++) {
                int y = mt[nb[i]];
                if (y != -1 && !bob[y]) { bob[y] = 1; q.push(y); }
            }
        }

        // 3) 출력
        string out;
        for (int r = 0; r < N; r++) {
            for (int c = 0; c < E; c++) {
                int u = r * E + c;
                out += (g[r][c] == 'X') ? 'X' : (bob[u] ? 'B' : 'A');
            }
            out += '\n';
        }
        out += '\n';
        cout << out;
    }
    return 0;
}