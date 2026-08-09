// CSES - Cycle Finding
// https://cses.fi/problemset/task/1197
//
// Time complexity:  O(n*m)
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
    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
    }
    vector<ll> dist(n + 1, 0);
    vector<int> parent(n + 1, -1);
    int x = -1;
    for (int i = 1; i <= n; i++) {
        x = -1;
        for (int u = 1; u <= n; u++) {
            for (auto it : adj[u]) {
                int v = it.first;
                int wt = it.second;
                if (dist[v] > dist[u] + wt) {
                    dist[v] = dist[u] + wt;
                    parent[v] = u;
                    x = v;
                }
            }
        }
    }
    if (x == -1) {
        cout << "NO\n";
        return;
    }
    for (int i = 0; i < n; i++) x = parent[x];
    vector<int> cycle;
    int curr = x;
    do {
        cycle.push_back(curr);
        curr = parent[curr];
    } while (curr != x);
    cycle.push_back(x);
    reverse(all(cycle));
    cout << "YES\n";
    for (int i = 0; i < (int)cycle.size(); i++)
        cout << cycle[i] << " ";
    cout << "\n";
}

int main() {
    fastio;
    int T = 1;
    while (T--) {
        solve();
    }
    return 0;
}