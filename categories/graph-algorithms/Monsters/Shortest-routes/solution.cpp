// CSES - Shortest Routes I
// https://cses.fi/problemset/task/1671
//
// Time complexity:  O((n + m) log n)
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
    vector<vector<pair<ll, ll>>> adj(n + 1);
    for (ll i = 0; i < m; i++) {
        ll a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
    }
    vector<ll> dist(n + 1, INF);
    priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, greater<pair<ll, ll>>> pq;
    dist[1] = 0;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto it = pq.top();
        pq.pop();
        ll wt = it.first;
        ll node = it.second;
        if (wt > dist[node]) continue;
        for (auto x : adj[node]) {
            ll adjnode = x.first;
            ll adjwt = x.second;
            if (dist[node] + adjwt < dist[adjnode]) {
                dist[adjnode] = dist[node] + adjwt;
                pq.push({dist[adjnode], adjnode});
            }
        }
    }
    for (ll i = 1; i <= n; i++)
        cout << dist[i] << " ";
    cout << "\n";
}

int main() {
    fastio();
    solve();
    return 0;
}