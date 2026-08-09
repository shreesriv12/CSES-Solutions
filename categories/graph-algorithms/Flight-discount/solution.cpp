// CSES - Flight Discount
// https://cses.fi/problemset/task/1195
//
// Time complexity:  O((n + m) log n)
// Space complexity: O(n + m)

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
using ld = long double;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr);
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second

const int INF = 1e9;
const ll LINF = 1e18;
const int MOD = 1e9 + 7;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> adj(n + 1);
    vector<vector<pair<int, int>>> revadj(n + 1);
    vector<array<ll, 3>> edges;
    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
        revadj[b].push_back({a, c});
        edges.push_back({a, b, c});
    }
    vector<ll> dist1(n + 1, LINF);
    vector<ll> dist2(n + 1, LINF);
    priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, greater<pair<ll, ll>>> pq1;
    priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, greater<pair<ll, ll>>> pq2;
    pq1.push({0, 1});
    dist1[1] = 0;
    pq2.push({0, n});
    dist2[n] = 0;
    while (!pq1.empty()) {
        auto it = pq1.top();
        pq1.pop();
        ll dis = it.first;
        int node = it.second;
        if (dis > dist1[node]) continue;
        for (auto it : adj[node]) {
            int adjnode = it.first;
            int wt = it.second;
            if (dist1[node] + wt < dist1[adjnode]) {
                dist1[adjnode] = wt + dist1[node];
                pq1.push({dist1[adjnode], adjnode});
            }
        }
    }
    while (!pq2.empty()) {
        auto it = pq2.top();
        pq2.pop();
        ll dis = it.first;
        int node = it.second;
        if (dis > dist2[node]) continue;
        for (auto it : revadj[node]) {
            int adjnode = it.first;
            int wt = it.second;
            if (dist2[node] + wt < dist2[adjnode]) {
                dist2[adjnode] = wt + dist2[node];
                pq2.push({dist2[adjnode], adjnode});
            }
        }
    }
    dist1[0] = 0;
    dist2[0] = 0;
    ll mindist = LLONG_MAX;
    for (auto it : edges) {
        int u = it[0];
        int v = it[1];
        int wt = it[2];
        mindist = min(mindist, dist1[u] + wt / 2 + dist2[v]);
    }
    cout << mindist << "\n";
}

int main() {
    fastio;
    int T = 1;
    while (T--) {
        solve();
    }
    return 0;
}