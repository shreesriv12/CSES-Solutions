// CSES - Flight Routes
// https://cses.fi/problemset/task/1196
//
// Time complexity:  O(k*m log(k*n))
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
    int n, m, k;
    cin >> n >> m >> k;
    priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, greater<pair<ll, ll>>> pq;
    vector<vector<pair<int, int>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
    }
    vector<int> cnt(n + 1, 0);
    vector<ll> answer;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto it = pq.top();
        pq.pop();
        ll d = it.first;
        int u = it.second;
        if (cnt[u] >= k) continue;
        if (u == n) {
            answer.push_back(d);
            if ((int)answer.size() == k) break;
        }
        cnt[u]++;
        for (auto it : adj[u]) {
            int adjnode = it.first;
            int wt = it.second;
            pq.push({d + wt, adjnode});
        }
    }
    for (int i = 0; i < k; i++)
        cout << answer[i] << " ";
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