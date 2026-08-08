// CSES - Counting Rooms
// https://cses.fi/problemset/task/1192
//
// Time complexity:  O(n*m)
// Space complexity: O(n*m)

#include <bits/stdc++.h>
using namespace std;

#define fastio() ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL)
#define ll long long

int dr[4] = {-1, 1, 0, 0};
int dc[4] = {0, 0, 1, -1};

void dfs(vector<string> &res, vector<vector<int>> &vis, int x, int y, int n, int m) {
    vis[x][y] = 1;
    for (int i = 0; i < 4; i++) {
        int nx = x + dr[i];
        int ny = y + dc[i];
        if (nx >= 0 && nx < n && ny >= 0 && ny < m && !vis[nx][ny] && res[nx][ny] == '.') {
            dfs(res, vis, nx, ny, n, m);
        }
    }
}

void solve() {
    ll n, m;
    cin >> n >> m;
    vector<string> res(n);
    for (int i = 0; i < n; i++) {
        cin >> res[i];
    }
    vector<vector<int>> vis(n, vector<int>(m, 0));

    int cnt = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (res[i][j] == '.') {
                if (!vis[i][j]) {
                    cnt++;
                    dfs(res, vis, i, j, n, m);
                }
            }
        }
    }
    cout << cnt << "\n";
}

int main() {
    fastio();
    solve();
    return 0;
}