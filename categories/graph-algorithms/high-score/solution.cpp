// CSES - High Score
// https://cses.fi/problemset/task/1673
//
// Time complexity:  O(n*m)
// Space complexity: O(n + m)

#include <bits/stdc++.h>
using namespace std;

#define fastio() ios::sync_with_stdio(false); cin.tie(nullptr)
#define endl '\n'
using ll = long long;
const ll INF = 4e18;

void solve() {
    ll n, m;
    cin >> n >> m;
    vector<ll> dist(n + 1, INF);
    vector<tuple<ll, ll, ll>> adj;
    vector<vector<int>> rev(n + 1);
    for (ll i = 0; i < m; i++) {
        ll a, b, c;
        cin >> a >> b >> c;
        c = -c;
        adj.push_back({a, b, c});
        rev[b].push_back(a);
    }
    dist[1] = 0;
    for (ll i = 1; i <= n - 1; i++) {
        for (auto &[u, v, w] : adj) {
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }
    vector<ll> bad(n + 1, 0);
    for (auto &[u, v, w] : adj) {
        if (dist[u] != INF && dist[u] + w < dist[v])
            bad[v] = 1;
    }
    vector<ll> canreach(n + 1, 0);
    queue<ll> q;
    q.push(n);
    canreach[n] = 1;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (auto v : rev[u]) {
            if (!canreach[v]) {
                canreach[v] = 1;
                q.push(v);
            }
        }
    }
    for (ll i = 1; i <= n; i++) {
        if (bad[i] && canreach[i]) {
            cout << -1 << "\n";
            return;
        }
    }
    cout << -dist[n] << "\n";
    return;
}

int main() {
    fastio();
    solve();
    return 0;
}