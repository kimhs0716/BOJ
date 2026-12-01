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
constexpr ll INF = 2e18;
constexpr ld eps = 1e-8;

void preprocess() {
    ll i, j;
}

struct SEG {
    ll n;
    vl seg, lazy;
    SEG(ll n) : n(n), seg(n<<2), lazy(n<<2) {}
    void push(ll i, ll l, ll r) {
        if (lazy[i] && l<r) {
            ll m = (l+r)>>1;
            seg[i<<1] += (m-l+1)*lazy[i];
            lazy[i<<1] += lazy[i];
            seg[i<<1|1] += (r-m)*lazy[i];
            lazy[i<<1|1] += lazy[i];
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
        update(i<<1, l, m, s, e, d);
        update(i<<1|1, m+1, r, s, e, d);
        seg[i] = seg[i<<1]+seg[i<<1|1];
    }
    void update(ll s, ll e, ll d) {
        update(1, 0, n-1, s, e, d);
    }
    ll query(ll i, ll l, ll r, ll s, ll e) {
        if (r<s || e<l) return 0;
        if (s<=l && r<=e) return seg[i];
        push(i, l, r);
        ll m = (l+r)>>1;
        return query(i<<1, l, m, s, e) + query(i<<1|1, m+1, r, s, e);
    }
    ll query(ll s, ll e) {
        return query(1, 0, n-1, s, e);
    }
    void clear() {
        fill(seg.begin(), seg.end(), 0LL);
        fill(lazy.begin(), lazy.end(), 0LL);
    }
};

void solve(ll tc) {
    ll i, j;
    ll n, m; cin>>n>>m;
    vvl mask(n);
    for (i=0;i<m;i++) {
        ll x; cin>>x;
        mask[x-1].push_back(i);
    }
    vl tar(n); cin>>tar;
    ll q; cin>>q;
    vector<tlll> query(q);
    for (auto &[l, r, a] : query) {
        cin>>l>>r>>a;
        --l; --r;
    }
    vl l(n, -1), r(n, q-1);
    SEG seg(m);
    vvl rev(q);
    while (true) {
        ll mx = -1;
        for (i=0;i<n;i++) {
            if (l[i]+1 < r[i]) {
                ll mi = (l[i]+r[i])>>1;
                rev[mi].push_back(i);
                mx = max(mx, mi);
            }
        }
        if (mx == -1) break;
        seg.clear();
        for (i=0;i<=mx;i++) {
            auto [li, ri, ai] = query[i];
            if (li<=ri) seg.update(li, ri, ai);
            else {
                seg.update(li, m-1, ai);
                seg.update(0, ri, ai);
            }
            while (rev[i].size()) {
                ll idx = rev[i].back();
                rev[i].pop_back();
                ll sum = 0;
                for (ll x : mask[idx]) {
                    sum += seg.query(x, x);
                    if (tar[idx] <= sum) break;
                }
                if (tar[idx] <= sum) r[idx] = i;
                else l[idx] = i;
            }
        }
    }
    seg.clear();
    for (auto [li, ri, ai] : query) {
        if (li<=ri) seg.update(li, ri, ai);
        else {
            seg.update(li, m-1, ai);
            seg.update(0, ri, ai);
        }
    }
    for (i=0;i<n;i++) {
        ll sum = 0;
        for (ll x : mask[i]) {
            sum += seg.query(x, x);
            if (tar[i] <= sum) break;
        }
        if (tar[i] <= sum) cout<<r[i]+1<<endl;
        else cout<<"NIE\n";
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
