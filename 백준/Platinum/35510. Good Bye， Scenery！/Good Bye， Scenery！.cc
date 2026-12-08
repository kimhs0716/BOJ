#include <bits/stdc++.h>

#include <utility>
#pragma GCC optimize ("O3,unroll-loops")
#pragma GCC target ("avx,avx2,fma")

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

// constexpr ll MOD = 1e9+7;
constexpr ll MOD = 998'244'353;
constexpr ll INF = 1e18;
constexpr ld eps = 1e-8;

void preprocess() {
    ll i, j;
}

struct SEG {
    ll n;
    vl seg, arr;
    SEG(vl &arr) : n(arr.size()), arr(arr), seg(n<<2) {
        init(1, 0, n-1);
    }
    SEG(ll n) : n(n), arr(n), seg(n<<2) {}
    void init(ll node, ll l, ll r) {
        if (l==r) {
            seg[node] = arr[l];
            return;
        }
        ll m = (l+r)>>1;
        init(node<<1, l, m);
        init(node<<1|1, m+1, r);
        seg[node] = seg[node<<1] + seg[node<<1|1];
    }
    ll query(ll node, ll l, ll r, ll s, ll e) {
        if (s<=l && r<=e) return seg[node];
        if (e<l || r<s) return 0;
        ll m = (l+r)>>1;
        return query(node<<1, l, m, s, e) + query(node<<1|1, m+1, r, s, e);
    }
    ll query(ll s, ll e) {
        if (e<s) return 0;
        return query(1, 0, n-1, s, e);
    }
    void update(ll node, ll l, ll r, ll tar, ll val) {
        if (l==r) {
            seg[node] = val;
            return;
        }
        ll m = (l+r)>>1;
        if (tar<=m) update(node<<1, l, m, tar, val);
        else update(node<<1|1, m+1, r, tar, val);
        seg[node] = seg[node<<1] + seg[node<<1|1];
    }
    void update(ll tar, ll val) {
        update(1, 0, n-1, tar, val);
    }
};

void solve(ll tc){
    ll i, j;
    ll n; cin>>n;
    vp arr(n);
    for (i=0;i<n;i++) {
        cin>>arr[i].first;
        arr[i].second = i;
    }
    sort(arr.begin(), arr.end(), [](pll x, pll y) {
        return x.first > y.first;
    });
    priority_queue<ll> pq;
    vl order(n);
    ll ptr = 0;
    for (ll pos=n;pos>=1;pos--) {
        while (ptr<n && arr[ptr].first>=pos) {
            pq.push(arr[ptr].second);
            ptr++;
        }
        if (pq.empty()) {
            cout<<"-1\n";
            return;
        }
        order[pos-1] = pq.top();
        pq.pop();
    }
    SEG seg(n);
    ll ans = 0;
    for (auto idx : order) {
        ans += seg.query(idx+1, n-1);
        seg.update(idx, 1);
    }
    cout<<ans<<endl;
}

int main() {
    setup();
    preprocess();

    ll testcase = 1;
    cin >> testcase;
    for (ll i = 1; i <= testcase; i++) {
        solve(i);
    }
}
