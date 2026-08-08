// CSES - Weird Algorithm
// https://cses.fi/problemset/task/1068
//
// Time complexity:  O(steps) — unbounded in theory (Collatz conjecture is open),
//                    but empirically very fast for all n within CSES constraints.
// Space complexity: O(1)

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n;
    cin >> n;

    cout << n;
    while (n != 1) {
        if (n % 2 == 0) n /= 2;
        else n = 3 * n + 1;
        cout << ' ' << n;
    }
    cout << '\n';

    return 0;
}
