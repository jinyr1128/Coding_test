#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

long long maxConfidence(vector<long long>& weight, const vector<int>& host,
                        const vector<int>& protocol) {
    long long base = 0;

    for (int i = static_cast<int>(weight.size()) - 1; i > 0; --i) {
        int h = host[i];

        switch (protocol[i]) {
            case 0:
                base += weight[i];
                weight[h] = max(0LL, weight[h] - weight[i]);
                break;
            case 1:
                weight[h] += weight[i];
                break;
            case 2:
                weight[h] = max(weight[h], weight[i]);
                break;
        }
    }

    return base + weight[0];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> weight(n);
    vector<int> host(n), protocol(n);

    for (auto& w : weight) cin >> w;
    for (int i = 1; i < n; ++i) cin >> host[i] >> protocol[i];

    cout << maxConfidence(weight, host, protocol) << '\n';
    return 0;
}