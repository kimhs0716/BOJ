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

struct PST {
    ll n;
    vector<tlll> node{{0, 0, 0}};
    vl root;
    PST(vl &a) : n(a.size()) {
        ll cur = init(0, n-1, a);
        root.push_back(cur);
    }
    ll init(ll l, ll r, vl &a) {
        ll cur = node.size();
        node.push_back({0, 0, 0});
        if (l==r) {
            node[cur][0] = a[l];
            return cur;
        }
        ll m = (l+r)>>1;
        ll lc = init(l, m, a);
        ll rc = init(m+1, r, a);
        node[cur][1] = lc;
        node[cur][2] = rc;
        node[cur][0] = node[lc][0] + node[rc][0];
        return cur;
    }
    ll update(ll p, ll l, ll r, ll tar, ll val) {
        tlll old = node[p];
        ll cur = node.size();
        node.push_back(old);
        if (l==r) {
            node[cur][0] = val;
            return cur;
        }
        ll m = (l+r)>>1;
        if (tar <= m) {
            ll ch = update(old[1], l, m, tar, val);
            node[cur][1] = ch;
        }
        else {
            ll ch = update(old[2], m+1, r, tar, val);
            node[cur][2] = ch;
        }
        ll lc = node[cur][1];
        ll rc = node[cur][2];
        node[cur][0] = node[lc][0] + node[rc][0];
        return cur;
    }
    void update(ll tar, ll val) {
        ll nr = update(root.back(), 0, n-1, tar, val);
        root.push_back(nr);
    }
    ll query(ll u, ll l, ll r, ll s, ll e) {
        if (!u || r<s || e<l) return 0;
        if (s<=l && r<=e) return node[u][0];
        ll m = (l+r)>>1;
        return query(node[u][1], l, m, s, e) + query(node[u][2], m+1, r, s, e);
    }
    ll query(ll ver, ll s, ll e) {
        return query(root[ver], 0, n-1, s, e);
    }
};

void solve(ll tc) {
    ll i, j;
    ll n; cin>>n;
    vl arr(n); cin>>arr;
    PST seg(arr);
    ll q; cin>>q;
    while (q--) {
        ll a, b, c, d; cin>>a>>b>>c;
        if (a==1) {
            seg.update(b-1, c);
        }
        else {
            cin>>d;
            cout<<seg.query(b, c-1, d-1)<<endl;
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
