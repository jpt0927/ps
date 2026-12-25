#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

    int N;
    cin >> N;

    vector<int> numbers(2 * N, 0);
    int C = 0, R = 0;
    vector<int> pallindrom(2 * N, 0);
    for (int i = 0; i < N; i++) {
        cin >> numbers[2 * i];
    }
    for (int i = 0; i < 2 * N; i++) {
        int max_len = min(i, 2 * N - 1 - i);
        int pall_len = 0;
        if (i < R) { // Manacher
            pall_len = min(pallindrom[2 * C - i], R - i);
        }
        for (int j = pall_len + 1; j <= max_len; j++) {
            if (numbers[i - j] == numbers[i + j]) {
                pall_len = j;
            } else {
                break;
            }
        }
        pallindrom[i] = pall_len;
        if (i + pall_len > R) {
            R = i + pall_len;
            C = i;
        }
    }

    int M;
    cin >> M;
    for (int i = 0; i < M; i++) {
        int S, E;
        cin >> S >> E;
        S = (S - 1) * 2;
        E = (E - 1) * 2;
        int len = (E - S) / 2;
        int mid = (S + E) / 2;
        if (pallindrom[mid] >= len) {
            cout << "1\n";
        } else {
            cout << "0\n";
        }
    }

    return 0;
}