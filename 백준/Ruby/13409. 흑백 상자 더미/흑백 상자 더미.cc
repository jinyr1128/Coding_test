#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct State {
    long long score;
    int boxes;
};

long long pileScore(const string& s) {
    long long unit = 1LL << 39, score = 0;
    bool fractional = false;
    for (char c : s) {
        if (c != s.front()) fractional = true;
        if (fractional) unit /= 2;
        score += (c == 'B' ? unit : -unit);
    }
    return score;
}

// 점수가 같은 부분집합 중에서는 상자가 가장 많은 것만 남긴다.
vector<State> enumerate(const vector<State>& piles, int l, int r, int sign) {
    vector<State> cur{{0, 0}}, next;
    for (int k = l; k < r; ++k) {
        long long delta = sign * piles[k].score;
        next.clear();
        next.reserve(2 * cur.size());
        size_t i = 0, j = 0;
        while (i < cur.size() || j < cur.size()) {
            if (j == cur.size() ||
                (i < cur.size() && cur[i].score < cur[j].score + delta)) {
                next.push_back(cur[i++]);
            } else if (i == cur.size() || cur[j].score + delta < cur[i].score) {
                next.push_back({cur[j].score + delta, cur[j].boxes + piles[k].boxes});
                ++j;
            } else {
                next.push_back({cur[i].score, max(cur[i].boxes, cur[j].boxes + piles[k].boxes)});
                ++i;
                ++j;
            }
        }
        cur.swap(next);
    }
    return cur;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<State> piles;
    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;
        piles.push_back({pileScore(s), static_cast<int>(s.size())});
    }

    auto left = enumerate(piles, 0, n / 2, 1);
    auto right = enumerate(piles, n / 2, n, -1);
    int answer = 0;
    size_t i = 0, j = 0;
    while (i < left.size() && j < right.size()) {
        if (left[i].score < right[j].score) ++i;
        else if (left[i].score > right[j].score) ++j;
        else {
            answer = max(answer, left[i].boxes + right[j].boxes);
            ++i;
            ++j;
        }
    }
    cout << answer << '\n';
}
