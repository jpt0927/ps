#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> byte(N, 0);
    vector<int> cost(N, 0);
    for (int i = 0; i < N; i++) {
        cin >> byte[i];
    }
    for (int i = 0; i < N; i++) {
        cin >> cost[i];
    }

    vector<vector<int>> dp(N + 1, vector<int>(10001, 0));
    for (int c = 0; c <= 10000; c++) {
        for (int i = 1; i <= N; i++) {
            dp[i][c] = dp[i - 1][c];
            if (c >= cost[i - 1]) {
                dp[i][c] = max(dp[i][c], dp[i - 1][c - cost[i - 1]] + byte[i - 1]);
            }
        }
        if (dp[N][c] >= M) {
            cout << c << '\n';
            break;
        }
    }

    return 0;
}