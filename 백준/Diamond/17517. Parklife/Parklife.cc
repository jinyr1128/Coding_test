#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;
using Gain = long long;
using Heap = priority_queue<Gain>;

struct Bridge {
    int start, end, value;
};

// 서로 겹치지 않는 두 구간에서는 같은 순위의 증가량끼리 더한다.
void mergeGains(Heap& dest, Heap& src, vector<Gain>& sums) {
    if (dest.size() < src.size()) dest.swap(src);
    sums.clear();
    while (!src.empty()) {
        sums.push_back(dest.top() + src.top());
        dest.pop();
        src.pop();
    }
    // 기존 값들을 모두 짝지은 뒤에 합을 다시 넣어야 순위가 섞이지 않는다.
    for (auto it = sums.rbegin(); it != sums.rend(); ++it)
        dest.push(*it);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Bridge> bridges(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> bridges[i].start >> bridges[i].end >> bridges[i].value;

    sort(bridges.begin() + 1, bridges.end(), [](const Bridge& a, const Bridge& b) {
        if (a.start != b.start) return a.start < b.start;
        return a.end > b.end;
    });

    // 0번은 모든 최상위 구간을 묶는 가상 루트다.
    vector<int> parent(n + 1), path;
    path.reserve(n);
    for (int i = 1; i <= n; ++i) {
        while (!path.empty() && bridges[path.back()].end <= bridges[i].start)
            path.pop_back();
        parent[i] = path.empty() ? 0 : path.back();
        path.push_back(i);
    }

    // 부모가 항상 먼저 정렬되므로 역순으로 처리하면 자식의 계산이 끝나 있다.
    vector<Heap> gains(n + 1);
    vector<Gain> sums;
    for (int i = n; i >= 1; --i) {
        gains[i].push(bridges[i].value);
        mergeGains(gains[parent[i]], gains[i], sums);
    }

    Gain answer = 0;
    for (int k = 1; k <= n; ++k) {
        if (!gains[0].empty()) {
            answer += gains[0].top();
            gains[0].pop();
        }
        if (k > 1) cout << ' ';
        cout << answer;
    }
    cout << '\n';
}
