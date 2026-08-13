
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
    cin>>n;
    ll sum=0;
    for(int i=0;i<n-1;i++)
    {
        int x;
        cin>>x;
        sum+=x;
    }
    ll tot=n*(n+1)/2;
    cout<<tot-sum<<"\n";

}

int main() {
    fastio();

    int t = 1;
    while (t--) {
        solve();
    }

    return 0;
}