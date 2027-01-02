#include <bits/stdc++.h>

#ifndef KIMHS
#pragma GCC optimize("O3,unroll-loops")
#endif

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
    for (auto &x : arr)
        is>>x;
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

struct SEG {
    ll n;
    vp seg, lazy;
    SEG(vp &a) : n(a.size()), seg(n<<2, {INF, INF}), lazy(n<<2, {INF, INF}) {
        init(1, 0, n-1, a);
    }
    void init(ll i, ll l, ll r, vp &a) {
        if (l==r) {
            seg[i] = a[l];
            return;
        }
        ll m = (l+r)>>1;
        init(i<<1, l, m, a);
        init(i<<1|1, m+1, r, a);
        seg[i] = min(seg[i<<1], seg[i<<1|1]);
    }
    void push(ll i, ll l, ll r) {
        if (lazy[i] != pll{INF, INF} && l < r) {
            ll m = (l+r)>>1;
            seg[i<<1] = min(seg[i<<1], lazy[i]);
            seg[i<<1|1] = min(seg[i<<1|1], lazy[i]);
            lazy[i<<1] = min(lazy[i<<1], lazy[i]);
            lazy[i<<1|1] = min(lazy[i<<1|1], lazy[i]);
            lazy[i] = {INF, INF};
        }
    }
    void update(ll i, ll l, ll r, ll s, ll e, pll v) {
        if (r<s || e<l) return;
        if (s<=l && r<=e) {
            seg[i] = min(seg[i], v);
            lazy[i] = min(lazy[i], v);
            return;
        }
        push(i, l, r);
        ll m = (l+r)>>1;
        update(i<<1, l, m, s, e, v);
        update(i<<1|1, m+1, r, s, e, v);
        seg[i] = min(seg[i<<1], seg[i<<1|1]);
    }
    void update(ll s, ll e, pll v) {
        update(1, 0, n-1, s, e, v);
    }
    pll query(ll i, ll l, ll r, ll s, ll e) {
        if (r<s || e<l) return {INF, INF};
        if (s<=l && r<=e) return seg[i];
        push(i, l, r);
        ll m = (l+r)>>1;
        return min(
            query(i<<1, l, m, s, e),
            query(i<<1|1, m+1, r, s, e)
        );
    }
    pll query(ll s, ll e) {
        return query(1, 0, n-1, s, e);
    }
};

void solve(ll tc) {
    ll i, j;
    ll n; cin>>n;
    vp arr(n);
    for (i=0;i<n;i++) {
        cin>>arr[i].first;
    }
    SEG seg(arr);
    ll q; cin>>q;
    for (i=0;i<q;i++) {
        ll l, r, x; cin>>l>>r>>x;
        seg.update(l-1, r-1, {x, i});
    }
    for (i=0;i<n;i++)
        arr[i] = seg.query(i, i);
    for (auto [a, b] : arr) {
        // cout<<a<<' '<<b<<endl;
        cout<<a<<' ';
    }
    cout<<endl;
    vl last(q);
    for (auto [a, b] : arr)
        last[b]++;
    ll ans = 0;
    for (auto x : last) {
        ans += x;
        cout<<ans<<' ';
    }
    cout<<endl;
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
