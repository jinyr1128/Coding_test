#include <algorithm>
#include <charconv>
#include <cstdio>
#include <vector>

using namespace std;
using Int = long long;

struct Dragon {
    int growth;
    Int height;
};

class GainSequence {
    struct Node {
        Int gain = 0, lazy = 0;
        int left = 0, right = 0, size = 0, height = 0;
    };

    vector<Node> tree;
    int root = 0;

    void add(int i, Int value) {
        if (i == 0) return;
        tree[i].gain += value;
        tree[i].lazy += value;
    }

    void push(int i) {
        if (tree[i].lazy != 0) {
            add(tree[i].left, tree[i].lazy);
            add(tree[i].right, tree[i].lazy);
            tree[i].lazy = 0;
        }
    }

    void pull(int i) {
        Node& x = tree[i];
        x.size = 1 + tree[x.left].size + tree[x.right].size;
        x.height = 1 + max(tree[x.left].height, tree[x.right].height);
    }

    int balance(int i) const {
        return tree[tree[i].left].height - tree[tree[i].right].height;
    }

    int rotate(int i, bool right) {
        push(i);
        int j = right ? tree[i].left : tree[i].right;
        push(j);
        if (right) {
            tree[i].left = tree[j].right;
            tree[j].right = i;
        } else {
            tree[i].right = tree[j].left;
            tree[j].left = i;
        }
        pull(i);
        pull(j);
        return j;
    }

    int insert(int i, int before, const Dragon& d) {
        if (i == 0) {
            Node leaf;
            leaf.gain = d.height + Int(before) * d.growth;
            leaf.size = leaf.height = 1;
            tree.push_back(leaf);
            return int(tree.size()) - 1;
        }

        push(i);
        int rank = before + tree[tree[i].left].size;  // 0부터 센 위치
        if (tree[i].gain >= d.height + Int(rank) * d.growth) {
            tree[i].right = insert(tree[i].right, rank + 1, d);
        } else {
            // 현재 노드와 오른쪽 전체가 새 원소 뒤로 한 칸씩 밀린다.
            tree[i].gain += d.growth;
            add(tree[i].right, d.growth);
            tree[i].left = insert(tree[i].left, before, d);
        }
        pull(i);
        if (balance(i) > 1) {
            if (balance(tree[i].left) < 0)
                tree[i].left = rotate(tree[i].left, false);
            return rotate(i, true);
        }
        if (balance(i) < -1) {
            if (balance(tree[i].right) > 0)
                tree[i].right = rotate(tree[i].right, true);
            return rotate(i, false);
        }
        return i;
    }

    void collect(int i, Int& sum, vector<Int>& answers) {
        if (i == 0) return;
        push(i);
        collect(tree[i].left, sum, answers);
        sum += tree[i].gain;
        answers.push_back(sum);
        collect(tree[i].right, sum, answers);
    }

public:
    explicit GainSequence(int n) {
        tree.reserve(n + 1);
        tree.emplace_back();  // 빈 자식
    }

    void insert(const Dragon& d) { root = insert(root, 0, d); }

    vector<Int> answers() {
        vector<Int> result;
        result.reserve(tree.size() - 1);
        Int sum = 0;
        collect(root, sum, result);
        return result;
    }
};

vector<Int> solve(vector<Dragon>& dragons) {
    sort(dragons.begin(), dragons.end(), [](const Dragon& a, const Dragon& b) {
        return a.growth < b.growth;
    });
    GainSequence gains(int(dragons.size()));
    for (const Dragon& d : dragons) gains.insert(d);
    return gains.answers();
}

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
    Int number() {
        int c = get();
        while (c != EOF && c <= ' ') c = get();
        Int value = 0;
        while ('0' <= c && c <= '9') {
            value = value * 10 + (c - '0');
            c = get();
        }
        return value;
    }
};

int main() {
    Input in;
    int n = int(in.number());
    vector<Dragon> dragons(n);
    for (Dragon& d : dragons) {
        d.growth = int(in.number());
        d.height = in.number();
    }

    vector<char> output(20 * n);
    char* pos = output.data();
    for (Int answer : solve(dragons)) {
        pos = to_chars(pos, output.data() + output.size(), answer).ptr;
        *pos++ = '\n';
    }
    fwrite(output.data(), 1, pos - output.data(), stdout);
    return 0;
}
