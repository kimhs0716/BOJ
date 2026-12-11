#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using vl = vector<ll>;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    ll n; cin>>n;
    ll t; cin>>t;
    assert(t != 0);
    set<ll> basis {t};
    for (ll i=1;i<n;i++) {
        ll x; cin>>x;
        assert(x != 0);
        for (auto it = basis.rbegin(); it != basis.rend(); it++) {
            ll b = *it;
            bool flag = true;
            ll j;
            for (j=63;j>=0;j--) {
                if ((b>>j)&1) {
                    break;
                }
            }
            if (((b>>j)&1) && ((x>>j)&1)) {
                x ^= b;
            }
        }
        if (x) basis.insert(x);
    }
    // for (auto b: basis) cout<<b<<endl;
    ll ans = 0;
    for (auto it = basis.rbegin(); it != basis.rend(); it++) {
        ll b = *it;
        if ((ans^b) > ans)
            ans ^= b;
    }
    cout<<ans<<endl;
}

