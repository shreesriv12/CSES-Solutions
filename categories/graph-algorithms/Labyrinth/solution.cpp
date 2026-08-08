// CSES - Labyrinth
// https://cses.fi/problemset/task/1193
//
// Time complexity:  O(n*m)
// Space complexity: O(n*m)

#include <bits/stdc++.h>
using namespace std;

#define fastio() ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL)
#define ll long long

int dr[4] = {-1, 1, 0, 0};
int dc[4] = {0, 0, 1, -1};
char mv[4] = {'U', 'D', 'R', 'L'};

void solve() {
    ll n, m;
    cin >> n >> m;
    vector<string> res(n);
    for (int i = 0; i < n; i++) {
        cin >> res[i];
    }
    vector<vector<int>> vis(n, vector<int>(m, 0));
    vector<vector<int>> pare(n, vector<int>(m, 0));

    queue<pair<int, int>> q;
    int dx = 0, dy = 0;
    int sx = 0, sy = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (res[i][j] == 'A') {
                q.push({i, j});
                vis[i][j] = 1;
                sx = i;
                sy = j;
            }
            if (res[i][j] == 'B') {
                dx = i;
                dy = j;
            }
        }
    }
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        if (x == dx && y == dy) break;
        for (int i = 0; i < 4; i++) {
            int nx = x + dr[i];
            int ny = y + dc[i];
            if (nx >= 0 && nx < n && ny >= 0 && ny < m && !vis[nx][ny] && res[nx][ny] != '#') {
                pare[nx][ny] = i;
                vis[nx][ny] = 1;
                q.push({nx, ny});
            }
        }
    }
    if (!vis[dx][dy]) {
        cout << "NO\n";
        return;
    }
    string path;
    int x = dx, y = dy;
    while (x != sx || y != sy) {
        int i = pare[x][y];
        path.push_back(mv[i]);
        x -= dr[i];
        y -= dc[i];
    }
    reverse(path.begin(), path.end());
    cout << "YES\n";
    cout << path.size() << "\n";
    cout << path << "\n";
}

int main() {
    fastio();
    solve();
    return 0;
}