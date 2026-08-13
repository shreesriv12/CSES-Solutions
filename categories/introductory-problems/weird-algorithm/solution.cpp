// CSES - Weird Algorithm
// https://cses.fi/problemset/task/1068
//
// Time complexity:  O(steps) — unbounded in theory (Collatz conjecture is open),
//                    but empirically very fast for all n within CSES constraints.
// Space complexity: O(1)

#include <bits/stdc++.h>
using namespace std;

#define fastio() ios::sync_with_stdio(false); cin.tie(nullptr)
#define ll long long
#define ull unsigned long long
#define ld long double
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define endl '\n'

const int MOD = 1e9 + 7;
const ll INF = 1e18;

void solve() {
    ll n;
    cin >> n;
    cout << n << " ";
    while (n > 1) {
        if (n % 2 == 0) {
            n = n / 2;
            cout << n << " ";
        } else {
            n = n * 3 + 1;
            cout << n << " ";
        }
    }
    cout << "\n";
}

int main() {
    fastio();

    int t = 1;
    while (t--) {
        solve();
    }

    return 0;
}