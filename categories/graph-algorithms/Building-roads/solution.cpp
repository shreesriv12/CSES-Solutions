// CSES - Building Roads
// https://cses.fi/problemset/task/1666
//
// Time complexity:  O((n + m) * α(n))
// Space complexity: O(n)

#include <bits/stdc++.h>
using namespace std;

#define fastio() ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL)
#define ll long long

class Disjointset {
public:
    vector<int> parent;
    vector<int> size;
    Disjointset(int n) {
        parent.resize(n + 1);
        size.resize(n + 1);
        for (int i = 0; i <= n; i++) {
            parent[i] = i;
            size[i] = 1;
        }
    }
    int findUPar(int node) {
        if (node == parent[node]) return node;
        return parent[node] = findUPar(parent[node]);
    }
    void findUnionBySize(int u, int v) {
        int ulpu = findUPar(u);
        int ulpv = findUPar(v);
        if (ulpu == ulpv) return;
        else if (size[ulpu] <= size[ulpv]) {
            size[ulpv] += size[ulpu];
            parent[ulpu] = ulpv;
        } else {
            size[ulpu] += size[ulpv];
            parent[ulpv] = ulpu;
        }
    }
};

void solve() {
    ll n, m;
    cin >> n >> m;
    Disjointset ds(n);
    while (m--) {
        ll a, b;
        cin >> a >> b;
        ds.findUnionBySize(a, b);
    }
    unordered_set<int> roads;
    for (int i = 1; i <= n; i++) {
        if (ds.findUPar(i) == i) roads.insert(i);
    }
    cout << roads.size() - 1 << "\n";
    vector<int> res(roads.begin(), roads.end());
    for (int i = 1; i < (int)res.size(); i++)
        cout << res[i - 1] << " " << res[i] << "\n";
}

int main() {
    fastio();
    solve();
    return 0;
}