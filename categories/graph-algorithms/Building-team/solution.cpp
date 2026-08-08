// CSES - Building Teams
// https://cses.fi/problemset/task/1668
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
    vector<int> teams(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        if (teams[i] != 0) continue;
        queue<int> q;
        q.push(i);
        teams[i] = 1;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (teams[v] == 0) {
                    teams[v] = 3 - teams[u];
                    q.push(v);
                } else if (teams[u] == teams[v]) {
                    cout << "IMPOSSIBLE\n";
                    return;
                }
            }
        }
    }
    for (int i = 1; i <= n; i++)
        cout << teams[i] << " ";
    cout << "\n";
}

int main() {
    fastio();
    solve();
    return 0;
}