#include <bits/stdc++.h>

#pragma GCC optimize("O3,unroll-loops")

using namespace std;

using ll = long long;
using vl = vector<ll>;
using vvl = vector<vl>;
using pll = pair<ll, ll>;
using ld = long double;
using vd = vector<ld>;
using ull = unsigned long long;
using vp = vector<pll>;
using vvp = vector<vp>;
using tlll = array<ll, 3>;

#define endl '\n'

void setup() {
#ifdef KIMHS
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#else
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
#endif
}

template <typename T>
istream& operator>>(istream &is, vector<T> &arr) {
    for (auto &x: arr) is>>x;
    return is;
}

template <typename T>
ostream& operator<<(ostream &os, vector<T> arr) {
    if (arr.size()==0) return os<<"()";
    os<<'(';
    for (ll i=0;i<arr.size()-1;i++) os<<arr[i]<<' ';
    if (arr.size()) os<<arr.back();
    return os<<')';
}

constexpr ll MOD = 1e9+7;
// constexpr ll MOD = 998'244'353;
constexpr ll INF = 4e18;
constexpr ld eps = 1e-8;

void preprocess() {
    ll i, j;
}

void solve(ll tc) {
    ll i, j;
    auto dist = [](ll x, ll y) {
        return x*x + y*y;
    };
    ll n; cin>>n;
    vp arr(n);
    for (auto &[x, y] : arr)
        cin>>x>>y;
    sort(arr.begin(), arr.end());
    function<ll(ll, ll)> f = [&](ll l, ll r) {
        if (r<=l) return INF;
        ll d = INF;
        ll m = (l+r)>>1;
        ll a = arr[m].first;
        d = min({d, f(l, m), f(m+1, r)});
        vp lp, rp;
        for (ll i=l;i<=m;i++)
            if (a-sqrt(d) <= arr[i].first)
                lp.push_back({arr[i].second, arr[i].first});
        for (ll i=m+1;i<=r;i++)
            if (arr[i].first <= a+sqrt(d))
                rp.push_back({arr[i].second, arr[i].first});
        // sort(lp.begin(), lp.end());
        // sort(rp.begin(), rp.end());
        for (auto [ly, lx] : lp) {
            ll idx = lower_bound(rp.begin(), rp.end(), pll{ly, -1}) - rp.begin();
            for (ll i=max(0LL, idx-10);i<min(idx+11, (ll)rp.size());i++) {
                auto [ry, rx] = rp[i];
                d = min(d, dist(lx-rx, ly-ry));
            }
        }
        for (auto [ry, rx] : rp) {
            ll idx = lower_bound(lp.begin(), lp.end(), pll{ry, -1}) - lp.begin();
            for (ll i=max(0LL, idx-10);i<min(idx+11, (ll)lp.size());i++) {
                auto [ly, lx] = lp[i];
                d = min(d, dist(lx-rx, ly-ry));
            }
        }
        auto cmp = [](const pll &a, const pll &b) {
            return a.second < b.second;
        };
        inplace_merge(
            arr.begin()+l,
            arr.begin()+m+1,
            arr.begin()+r+1,
            cmp
        );
        return d;
    };
    cout<<f(0, n-1)<<endl;
}

int main() {
    setup();
    preprocess();

    ll testcase = 1;
    // cin >> testcase;
    for (ll i = 1; i <= testcase; i++) {
        solve(i);
    }
}
