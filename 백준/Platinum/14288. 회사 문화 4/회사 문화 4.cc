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
    SEG(ll n) : n(n), seg(n<<1), lazy(n<<1) {}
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
    ll n, q; cin>>n>>q;
    vvl adj(n);
    for (i=0;i<n;i++) {
        ll p; cin>>p;
        if (--p < 0) continue;
        adj[p].push_back(i);
    }
    vl in(n), out(n);
    ll time = 0;
    function<void(ll)> dfs = [&](ll u) {
        in[u] = time++;
        for (ll v : adj[u])
            dfs(v);
        out[u] = time-1;
    };
    dfs(0);
    // cout<<in<<endl;
    // cout<<out<<endl;
    SEG up(n), down(n);
    ll type = 0;
    while (q--) {
        ll a, b, c; cin>>a;
        if (a==3) {
            type ^= 1;
        }
        else if (a==2) {
            cin>>b;
            cout<<up.query(in[b-1], out[b-1]) + down.query(in[b-1], in[b-1])<<endl;
        }
        else {
            cin>>b>>c;
            if (type) up.update(in[b-1], in[b-1], c);
            else down.update(in[b-1], out[b-1], c);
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

