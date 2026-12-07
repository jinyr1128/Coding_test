#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

constexpr unsigned char TOP_RIGHT = 1;
constexpr unsigned char BOTTOM_LEFT = 2;
constexpr unsigned char WALL = 4;

struct Answer {
    int side, x, y;
};

// 옆면에 닿은 벽을 8방향으로 따라간다. 그 벽에 닿는 빈칸에도 표시한다.
void markSide(vector<unsigned char>& cells, int w, int h, unsigned char side) {
    const int stride = w + 2;
    vector<int> pending;
    auto touch = [&](int pos) {
        if (cells[pos] & side) return;
        cells[pos] |= side;
        if (cells[pos] & WALL) pending.push_back(pos);
    };

    const int row = (side == TOP_RIGHT ? 1 : h);
    const int col = (side == TOP_RIGHT ? w : 1);
    for (int x = 1; x <= w; ++x) touch(row * stride + x);
    for (int y = 1; y <= h; ++y) touch(y * stride + col);

    const int offsets[] = {-stride-1, -stride, -stride+1, -1, 1,
                            stride-1,  stride,  stride+1};
    while (!pending.empty()) {
        int pos = pending.back();
        pending.pop_back();
        for (int offset : offsets) touch(pos + offset);
    }
}

struct Squares {
    int empty = 0, noTopRight = 0, noBottomLeft = 0;
};

int grow(int right, int below, int diagonal) {
    return 1 + min({right, below, diagonal});
}

Answer solve(vector<unsigned char>& cells, int w, int h) {
    const int stride = w + 2;
    markSide(cells, w, h, TOP_RIGHT);
    markSide(cells, w, h, BOTTOM_LEFT);

    // 두 끝점은 벽 탐색이 끝난 후에만 장애물 설치 대상에서 제외한다.
    cells[stride + 1] |= WALL;
    cells[h * stride + w] |= WALL;

    Answer best{0, 0, 0};
    vector<Squares> below(w + 2), row(w + 2);
    for (int y = h; y >= 1; --y) {
        for (int x = w; x >= 1; --x) {
            unsigned char cell = cells[y * stride + x];
            const Squares& r = row[x + 1];
            const Squares& b = below[x];
            const Squares& d = below[x + 1];
            Squares& cur = row[x];

            cur.empty = (cell & WALL) ? 0 : grow(r.empty, b.empty, d.empty);
            cur.noTopRight = (cell & TOP_RIGHT) ? 0 :
                grow(r.noTopRight, b.noTopRight, d.noTopRight);
            cur.noBottomLeft = (cell & BOTTOM_LEFT) ? 0 :
                grow(r.noBottomLeft, b.noBottomLeft, d.noBottomLeft);

            int side = 1 + max(cur.noTopRight, cur.noBottomLeft);
            if (side <= cur.empty && (best.side == 0 || side < best.side)) {
                best = {side, x, y};
                if (side == 1) return best;
            }
        }
        row.swap(below);
    }
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int w, h;
    cin >> w >> h;
    const int stride = w + 2;
    vector<unsigned char> cells(stride * (h + 2));
    for (int y = 1; y <= h; ++y) {
        string line;
        cin >> line;
        for (int x = 1; x <= w; ++x)
            if (line[x - 1] == '#') cells[y * stride + x] = WALL;
    }

    Answer ans = solve(cells, w, h);
    if (ans.side == 0) cout << "Impossible\n";
    else cout << ans.side << ' ' << ans.x << ' ' << ans.y << '\n';
    return 0;
}
