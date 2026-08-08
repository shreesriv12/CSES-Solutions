// CSES - Monsters
// https://cses.fi/problemset/task/1194
//
// Time complexity:  O(n*m)
// Space complexity: O(n*m)

#include <bits/stdc++.h>
using namespace std;

#define fastio() ios::sync_with_stdio(false); cin.tie(nullptr)
#define endl '\n'

int dr[4] = {-1, 1, 0, 0};
int dc[4] = {0, 0, 1, -1};
char mv[4] = {'U', 'D', 'R', 'L'};
const int INF = 1e9;

void solve() {
    int n, m;
    cin >> n >> m;

    vector<string> res(n);
    for (int i = 0; i < n; i++)
        cin >> res[i];

    vector<vector<int>> monstertime(n, vector<int>(m, INF));
    queue<pair<int, int>> q;

    int sr = -1, sc = -1;

    // Monster BFS init
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (res[i][j] == 'M') {
                q.push({i, j});
                monstertime[i][j] = 0;
            } else if (res[i][j] == 'A') {
                sr = i;
                sc = j;
            }
        }
    }

    // Monster BFS
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int d = 0; d < 4; d++) {
            int nx = r + dr[d];
            int ny = c + dc[d];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (res[nx][ny] == '#') continue;
            if (monstertime[nx][ny] == INF) {
                monstertime[nx][ny] = monstertime[r][c] + 1;
                q.push({nx, ny});
            }
        }
    }

    // A (player) BFS
    vector<vector<int>> dista(n, vector<int>(m, INF));
    vector<vector<pair<int, int>>> parent(n, vector<pair<int, int>>(m, {-1, -1}));
    vector<vector<char>> movedir(n, vector<char>(m));

    queue<pair<int, int>> qa;
    qa.push({sr, sc});
    dista[sr][sc] = 0;

    pair<int, int> escape = {-1, -1};

    while (!qa.empty()) {
        auto [r, c] = qa.front();
        qa.pop();

        if (r == 0 || c == 0 || r == n - 1 || c == m - 1) {
            escape = {r, c};
            break;
        }

        for (int d = 0; d < 4; d++) {
            int nx = r + dr[d];
            int ny = c + dc[d];

            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (res[nx][ny] == '#') continue;
            if (dista[nx][ny] != INF) continue;

            if (dista[r][c] + 1 < monstertime[nx][ny]) {
                dista[nx][ny] = dista[r][c] + 1;
                parent[nx][ny] = {r, c};
                movedir[nx][ny] = mv[d];
                qa.push({nx, ny});
            }
        }
    }

    if (escape.first == -1) {
        cout << "NO\n";
        return;
    }

    // Path reconstruction
    string path;
    int r = escape.first, c = escape.second;
    while (!(r == sr && c == sc)) {
        path.push_back(movedir[r][c]);
        auto p = parent[r][c];
        r = p.first;
        c = p.second;
    }
    reverse(path.begin(), path.end());

    cout << "YES\n";
    cout << path.size() << endl;
    cout << path << endl;
}

int main() {
    fastio();
    solve();
    return 0;
}