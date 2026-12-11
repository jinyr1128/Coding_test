#include <array>
#include <cstdio>
#include <string>
#include <vector>

class Input {
    char buffer[1 << 16];
    std::size_t pos = 0, size = 0;
    int get() {
        if (pos == size) {
            size = std::fread(buffer, 1, sizeof(buffer), stdin);
            pos = 0;
            if (size == 0) return EOF;
        }
        return buffer[pos++];
    }
public:
    void read(std::string& word) {
        word.clear();
        int c = get();
        while (c != EOF && c <= ' ') c = get();
        while (c > ' ') {
            word.push_back(static_cast<char>(c));
            c = get();
        }
    }
};

struct Prefix {
    std::array<int, 4> child{};
    int parent = 0;
    int seen = 0;
};

struct Suffix {
    std::array<int, 4> child{};
    int terminalPrefix = 0;
    int copies = 0;
    int firstQuery = -1;
};

int letter(char c) {
    switch (c) {
        case 'A': return 0;
        case 'C': return 1;
        case 'G': return 2;
        default:  return 3;  // U
    }
}

template<class Node>
int extend(std::vector<Node>& nodes, int u, int c) {
    int v = nodes[u].child[c];
    if (v == 0) {
        v = static_cast<int>(nodes.size());
        nodes[u].child[c] = v;
        nodes.emplace_back();
    }
    return v;
}

template<class Node, class Iterator>
int findNode(const std::vector<Node>& nodes, Iterator first, Iterator last) {
    int u = 0;
    for (; first != last; ++first) {
        u = nodes[u].child[letter(*first)];
        if (u == 0) return -1;
    }
    return u;
}

struct Query {
    int prefix = 0, next = -1, answer = 0;
};

int main() {
    Input in;
    std::string word;
    in.read(word);
    const int n = std::stoi(word);
    in.read(word);
    const int m = std::stoi(word);
    std::vector<Prefix> prefix(1);
    std::vector<Suffix> suffix(1);

    for (int i = 0; i < n; ++i) {
        in.read(word);
        int p = 0, s = 0;
        for (char c : word) {
            int v = extend(prefix, p, letter(c));
            prefix[v].parent = p;
            p = v;
        }
        for (auto it = word.rbegin(); it != word.rend(); ++it)
            s = extend(suffix, s, letter(*it));
        suffix[s].terminalPrefix = p;
        ++suffix[s].copies;
    }

    std::vector<Query> queries(m);
    for (int i = 0; i < m; ++i) {
        in.read(word);
        int p = findNode(prefix, word.begin(), word.end());
        in.read(word);
        if (p < 0) continue;
        int s = findNode(suffix, word.rbegin(), word.rend());
        if (s < 0) continue;
        queries[i].prefix = p;
        queries[i].next = suffix[s].firstQuery;
        suffix[s].firstQuery = i;
    }

    // 음수 ~s는 s의 서브트리를 모두 방문하고 나오는 시점이다.
    std::vector<int> events{0};
    while (!events.empty()) {
        const int event = events.back();
        events.pop_back();
        const bool leaving = event < 0;
        const int s = leaving ? ~event : event;
        const Suffix& node = suffix[s];
        for (int i = node.firstQuery; i >= 0; i = queries[i].next) {
            int count = prefix[queries[i].prefix].seen;
            queries[i].answer += leaving ? count : -count;
        }
        if (leaving) continue;

        // 이 노드에서 끝나는 단어는 모든 접두사의 누적 개수에 기여한다.
        for (int p = node.terminalPrefix; p != 0; p = prefix[p].parent)
            prefix[p].seen += node.copies;

        events.push_back(~s);
        for (int v : node.child)
            if (v != 0) events.push_back(v);
    }

    std::string output;
    output.reserve(1 << 16);
    for (const auto& q : queries) {
        output += std::to_string(q.answer);
        output.push_back('\n');
        if (output.size() >= (1 << 16)) {
            std::fwrite(output.data(), 1, output.size(), stdout);
            output.clear();
        }
    }
    std::fwrite(output.data(), 1, output.size(), stdout);
}
