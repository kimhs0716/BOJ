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
    vl seg, lazy;
    SEG(vl &a) : n(a.size()), seg(n<<1), lazy(n<<1) {
        init(0, 0, n-1, a);
    }
    void init(ll i, ll l, ll r, vl &a) {
        if (l==r) {
            seg[i] = a[l];
            return;
        }
        ll m = (l+r)>>1;
        ll ri = i+2*(m-l+1);
        init(i+1, l, m, a);
        init(ri, m+1, r, a);
        seg[i] = seg[i+1] + seg[ri];
    }
    void push(ll i, ll l, ll r) {
        if (l<r && lazy[i]) {
            ll m = (l+r)>>1;
            ll ri = i+2*(m-l+1);
            seg[i+1] += (m-l+1) * lazy[i];
            lazy[i+1] += lazy[i];
            seg[ri] += (r-m) * lazy[i];
            lazy[ri] += lazy[i];
        }
        lazy[i] = 0;
    }
    void update(ll i, ll l, ll r, ll s, ll e, ll d) {
        if (r<s || e<l) return;
        if (s<=l && r<=e) {
            seg[i] += (r-l+1) * d;
            lazy[i] += d;
            return;
        }
        push(i, l, r);
        ll m = (l+r)>>1;
        ll ri = i+2*(m-l+1);
        update(i+1, l, m, s, e, d);
        update(ri, m+1, r, s, e, d);
        seg[i] = seg[i+1] + seg[ri];
    }
    void update(ll s, ll e, ll d) {
        update(0, 0, n-1, s, e, d);
    }
    ll query(ll i, ll l, ll r, ll s, ll e) {
        if (r<s || e<l) return 0;
        if (s<=l && r<=e) return seg[i];
        push(i, l, r);
        ll m = (l+r)>>1;
        ll ri = i+2*(m-l+1);
        return query(i+1, l, m, s, e) + query(ri, m+1, r, s, e);
    }
    ll query(ll s, ll e) {
        return query(0, 0, n-1, s, e);
    }
};

void solve(ll tc) {
    ll i, j;
    ll n, q1, q2; cin>>n>>q1>>q2;
    vl arr(n);
    for (auto &x : arr) cin>>x;
    SEG seg(arr);
    q1 += q2;
    while (q1--) {
        ll a, b, c, d; cin>>a>>b>>c;
        if (a==1) {
            cout<<seg.query(b-1, c-1)<<endl;
        }
        else {
            cin>>d;
            seg.update(b-1, c-1, d);
        }
    }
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
