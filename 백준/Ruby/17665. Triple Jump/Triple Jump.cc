#include <algorithm>
#include <charconv>
#include <cstdio>
#include <vector>

using namespace std;

class Input {
    char data[1 << 16];
    size_t pos = 0, end = 0;

    int get() {
        if (pos == end) {
            end = fread(data, 1, sizeof(data), stdin);
            pos = 0;
            if (end == 0) return EOF;
        }
        return data[pos++];
    }

public:
    int number() {
        int c = get();
        while (c != EOF && c <= ' ') c = get();
        int value = 0;
        while ('0' <= c && c <= '9') {
            value = value * 10 + c - '0';
            c = get();
        }
        return value;
    }
};

struct Node {
    int pairSum = 0;
    int tripleSum = 0;
    int pendingThird = 0;
};

// 리프의 위치는 첫 도약점 a이다.
class JumpTree {
    int size = 1;
    vector<Node> tree;

    void apply(int node, int third) {
        Node& v = tree[node];
        if (v.pairSum == 0) return;
        v.tripleSum = max(v.tripleSum, v.pairSum + third);
        v.pendingThird = max(v.pendingThird, third);
    }

    void push(int node) {
        int third = tree[node].pendingThird;
        if (third == 0) return;
        apply(node * 2, third);
        apply(node * 2 + 1, third);
        tree[node].pendingThird = 0;
    }

public:
    explicit JumpTree(int n) {
        while (size < n) size *= 2;
        tree.resize(size * 2);
    }

    void activate(int a, int sum) {
        int leaf = size + a;
        if (tree[leaf].pairSum >= sum) return;

        int node = 1;
        for (int bit = size / 2; bit > 0; bit /= 2) {
            // 과거의 세 번째 점은 지금 추가할 쌍과 결합할 수 없다.
            push(node);
            node = node * 2 + ((a & bit) != 0);
        }
        tree[leaf].pairSum = sum;
        for (node = leaf / 2; node > 0; node /= 2) {
            const Node& left = tree[node * 2];
            const Node& right = tree[node * 2 + 1];
            tree[node].pairSum = max(left.pairSum, right.pairSum);
            tree[node].tripleSum = max(left.tripleSum, right.tripleSum);
        }
    }

    void finishAt(int third) { apply(1, third); }

    int bestFrom(int first) {
        int node = 1, answer = 0;
        for (int bit = size / 2; bit > 0; bit /= 2) {
            push(node);
            node *= 2;
            if (first & bit) {
                ++node;
            } else {
                answer = max(answer, tree[node + 1].tripleSum);
            }
        }
        return max(answer, tree[node].tripleSum);
    }
};

struct Event {
    int first, next;
};

vector<int> solve(const vector<int>& value, const vector<int>& left,
                  const vector<int>& right) {
    const int n = int(value.size()), q = int(left.size());
    vector<int> queryHead(n, -1), nextQuery(q), answer(q);
    for (int i = 0; i < q; ++i) {
        nextQuery[i] = queryHead[right[i]];
        queryHead[right[i]] = i;
    }

    vector<int> head(n, -1), stack;
    vector<Event> events;
    events.reserve(2 * n);
    stack.reserve(n);
    auto schedule = [&](int a, int b) {
        int start = 2 * b - a;
        if (start < n) {
            events.push_back({a, head[start]});
            head[start] = int(events.size()) - 1;
        }
    };

    JumpTree tree(n);
    for (int r = 0; r < n; ++r) {
        // r을 두 번째 점으로 쓸 때 후보가 되는 첫 번째 점들을 찾는다.
        while (!stack.empty() && value[stack.back()] < value[r]) {
            schedule(stack.back(), r);
            stack.pop_back();
        }
        if (!stack.empty()) {
            schedule(stack.back(), r);
            if (value[stack.back()] == value[r]) stack.pop_back();
        }
        stack.push_back(r);

        // r = 2*b-a인 쌍은 이번 위치부터 세 번째 점을 고를 수 있다.
        for (int e = head[r]; e != -1; e = events[e].next) {
            int a = events[e].first;
            int b = (a + r) / 2;
            tree.activate(a, value[a] + value[b]);
        }
        tree.finishAt(value[r]);
        for (int i = queryHead[r]; i != -1; i = nextQuery[i])
            answer[i] = tree.bestFrom(left[i]);
    }
    return answer;
}

int main() {
    Input in;
    int n = in.number();
    vector<int> value(n);
    for (int& x : value) x = in.number();
    int q = in.number();
    vector<int> left(q), right(q);
    for (int i = 0; i < q; ++i) {
        left[i] = in.number() - 1;
        right[i] = in.number() - 1;
    }
    vector<char> output(10 * q);
    char* pos = output.data();
    for (int x : solve(value, left, right)) {
        pos = to_chars(pos, output.data() + output.size(), x).ptr;
        *pos++ = '\n';
    }
    fwrite(output.data(), 1, pos - output.data(), stdout);
    return 0;
}
