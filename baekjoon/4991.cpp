#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int dy[4] = {-1, 0, 1, 0};
int dx[4] = {0, 1, 0, -1};

bool OutOfBound(int y, int x, int h, int w) {
    return !(y >= 0 && y < h && x >= 0 && x < w);
}

void BFS(vector<int>& pivot, vector<vector<int>>& map, vector<vector<int>>& dist) {
    int h = map.size();
    int w = map[0].size();
    vector<vector<bool>> visited = vector<vector<bool>>(h, vector<bool>(w, false));
    queue<vector<int>> next;
    next.push(pivot);
    visited[pivot[0]][pivot[1]] = true;
    dist[pivot[0]][pivot[1]] = 0;
    while (!next.empty()) {
        vector<int> cur = next.front();
        next.pop();

        int cy = cur[0]; int cx = cur[1];
        int cd = dist[cy][cx];

        for (int i = 0; i < 4; i++) {
            int ny = cy + dy[i];
            int nx = cx + dx[i];

            if (OutOfBound(ny, nx, h, w)) {
                continue;
            }
            if (visited[ny][nx]) {
                continue;
            }
            if (map[ny][nx] == 2) {
                continue;
            }

            dist[ny][nx] = cd + 1;
            visited[ny][nx] = true;
            next.push({ny, nx});
        }
    }
}

int minDist(int current_index, int visited, const vector<vector<int>>& dist_dirts, vector<vector<int>>& dp) {
    int num_dirts = dist_dirts.size();
    if (dp[current_index][visited] != -1) {
        return dp[current_index][visited];
    }
    if (visited == (1 << num_dirts) - 1) {
        return 0;
    }

    int min_distance = 1 << 30;
    for (int i = 0; i < num_dirts; i++) {
        if (((1 << i) & visited) > 0) {
            continue;
        }
        int current_distance = dist_dirts[current_index][i] + minDist(i, (visited | (1 << i)), dist_dirts, dp);
        if (current_distance < min_distance) {
            min_distance = current_distance;
        }
    }

    dp[current_index][visited] = min_distance;
    return min_distance;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

    int w, h;
    while (true) {
        cin >> w >> h;
        if (w == 0 && h == 0) {
            break;
        }

        vector<vector<int>> map = vector<vector<int>>(h, vector<int>(w, 0));
        vector<vector<int>> dirts;
        vector<int> robot;
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                char c;
                cin >> c;
                if (c == '.') {
                    map[y][x] = 0;
                } else if (c == '*') {
                    map[y][x] = 1;
                    dirts.push_back({y, x});
                } else if (c == 'x') {
                    map[y][x] = 2;
                } else if (c == 'o') {
                    map[y][x] = 0;
                    robot = {y, x};
                }
            }
        }

        int num_dirts = dirts.size();
        if (num_dirts == 0) {
            cout << 0 << '\n';
            continue;
        }

        bool cannot = false;
        vector<int> dist_from_robot = vector<int>(num_dirts, 0);
        vector<vector<int>> dist_map = vector<vector<int>>(h, vector<int>(w, -1));
        BFS(robot, map, dist_map);
        for (int i = 0; i < num_dirts; i++) {
            dist_from_robot[i] = dist_map[dirts[i][0]][dirts[i][1]];
            if (dist_from_robot[i] == -1) {
                cannot = true;
            }
        }

        if (cannot) {
            cout << -1 << '\n';
            continue;
        }

        vector<vector<int>> dist_dirts = vector<vector<int>>(num_dirts, vector<int>(num_dirts, 0));
        for (int i = 0; i < num_dirts; i++) {
            vector<vector<int>> dist_map = vector<vector<int>>(h, vector<int>(w, -1));
            BFS(dirts[i], map, dist_map);
            for (int j = 0; j < num_dirts; j++) {
                int dist_to = dist_map[dirts[j][0]][dirts[j][1]];
                dist_dirts[i][j] = dist_to;
            }
        }
        
        int min_distance = 1 << 30;
        vector<vector<int>> dp = vector<vector<int>>(num_dirts, vector<int>(1 << num_dirts, -1));
        for (int i = 0; i < num_dirts; i++) {
            int current_distance = dist_from_robot[i] + minDist(i, 1 << i, dist_dirts, dp);
            if (current_distance < min_distance) {
                min_distance = current_distance;
            }
        }

        cout << min_distance << '\n';
    }

    return 0;
}