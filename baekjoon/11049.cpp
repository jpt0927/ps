#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

    int N;
    cin >> N;

    vector<vector<long long>> num(N, vector<long long>(2));
    for (int i = 0; i < N; i++) {
        cin >> num[i][0] >> num[i][1];
    }

    vector<vector<long long>> dp(N, vector<long long>(N, 1LL << 60));
    for (int i = 0; i < N; i++) {
        dp[i][i] = 0;
    }

    for (int i = 1; i < N; i++) {
        for (int j = 0; j < N - i; j++) {
            for (int l = 0; l < i; l++) {
                dp[j][j + i] = min(dp[j][j + l] + dp[j + l + 1][j + i] + num[j][0] * num[j + l][1] * num[j + i][1], dp[j][j + i]);
            }
        }
    }

    cout << dp[0][N - 1] << '\n';
    return 0;
}