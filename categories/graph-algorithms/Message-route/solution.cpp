// CSES - Message Route
// https://cses.fi/problemset/task/1667
//
// Time complexity:  O(n + m)
// Space complexity: O(n + m)

#include <bits/stdc++.h>
using namespace std;

#define fastio() ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL)
#define ll long long

void solve() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    while (m--) {
        ll x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    vector<int> parent(n + 1, -1);
    vector<bool> vis(n + 1, false);
    queue<int> q;
    q.push(1);
    vis[1] = true;
    parent[1] = -1;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (u == n) break;
        for (auto v : adj[u]) {
            if (!vis[v]) {
                q.push(v);
                vis[v] = true;
                parent[v] = u;
            }
        }
    }
    if (!vis[n]) {
        cout << "IMPOSSIBLE\n";
        return;
    }
    vector<int> path;
    for (int i = n; i != -1; i = parent[i]) {
        path.push_back(i);
    }
    reverse(path.begin(), path.end());
    cout << path.size() << "\n";
    for (int i = 0; i < (int)path.size(); i++)
        cout << path[i] << " ";
    cout << '\n';
}

int main() {
    fastio();
    solve();
    return 0;
}