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
    vl seg;
    SEG(vl &a) : n(a.size()), seg(n<<2) {
        init(1, 0, n-1, a);
    }
    void init(ll i, ll l, ll r, vl &a) {
        if (l==r) {
            seg[i] = a[l];
            return;
        }
        ll m = (l+r)>>1;
        init(i<<1, l, m, a);
        init(i<<1|1, m+1, r, a);
        seg[i] = seg[i<<1]+seg[i<<1|1];
    }
    void update(ll i, ll l, ll r, ll tar, ll val) {
        if (l==r) {
            seg[i] += val;
            return;
        }
        ll m = (l+r)>>1;
        if (tar <= m) update(i<<1, l, m, tar, val);
        else update(i<<1|1, m+1, r, tar, val);
        seg[i] = seg[i<<1]+seg[i<<1|1];
    }
    void update(ll tar, ll val) {
        update(1, 0, n-1, tar, val);
    }
    ll query(ll i, ll l, ll r, ll s, ll e) {
        if (r<s || e<l) return 0;
        if (s<=l && r<=e) return seg[i];
        ll m = (l+r)>>1;
        return query(i<<1, l, m, s, e) + query(i<<1|1, m+1, r, s, e);
    }
    ll query(ll s, ll e) {
        return query(1, 0, n-1, s, e);
    }
    ll kth(ll k) {
        ll i=1, l=0, r=n-1;
        while (l<r) {
            ll m = (l+r)>>1;
            if (seg[i<<1] < k) {
                k -= seg[i<<1];
                i = i<<1|1;
                l = m+1;
            }
            else {
                i <<= 1;
                r = m;
            }
        }
        return l;
    }
};

void solve(ll tc) {
    ll i, j;
    ll n, m, k; cin>>n>>m>>k;
    vl freq(n+1);
    while (m--) {
        ll x; cin>>x;
        freq[x]++;
    }
    SEG seg(freq);
    while (k--) {
        ll x; cin>>x;
        ll cnt = seg.query(0, x);
        ll idx = seg.kth(cnt+1);
        cout<<idx<<endl;
        seg.update(idx, -1);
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
