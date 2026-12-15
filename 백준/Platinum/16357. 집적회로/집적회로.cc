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
    SEG(ll n) : n(n), seg(n<<2), lazy(n<<2) {}
    void push(ll i, ll l, ll r) {
        if (l<r && lazy[i]) {
            seg[i<<1] += lazy[i];
            lazy[i<<1] += lazy[i];
            seg[i<<1|1] += lazy[i];
            lazy[i<<1|1] += lazy[i];
        }
        lazy[i] = 0;
    }
    void update(ll i, ll l, ll r, ll s, ll e, ll d) {
        if (r<s || e<l) return;
        if (s<=l && r<=e) {
            seg[i] += d;
            lazy[i] += d;
            return;
        }
        push(i, l, r);
        ll m = (l+r)>>1;
        update(i<<1, l, m, s, e, d);
        update(i<<1|1, m+1, r, s, e, d);
        seg[i] = max(seg[i<<1], seg[i<<1|1]);
    }
    void update(ll s, ll e, ll d) {
        update(1, 0, n-1, s, e, d);
    }
    ll query(ll i, ll l, ll r, ll s, ll e) {
        if (r<s || e<l) return 0;
        if (s<=l && r<=e) return seg[i];
        push(i, l, r);
        ll m = (l+r)>>1;
        return max(query(i<<1, l, m, s, e), query(i<<1|1, m+1, r, s, e));
    }
    ll query(ll s, ll e) {
        return query(1, 0, n-1, s, e);
    }
};

void solve(ll tc) {
    ll i, j;
    ll n; cin>>n;
    vp arr(n);
    vl comp;
    for (auto &[a, b] : arr) {
        ll c, d; cin>>c>>b>>d>>a;
        comp.push_back(a);
        comp.push_back(b);
    }
    sort(comp.begin(), comp.end());
    comp.erase(unique(comp.begin(), comp.end()), comp.end());
    ll m = comp.size();
    SEG seg(m);
    vvp point(m);
    for (auto &[a, b] : arr) {
        a = lower_bound(comp.begin(), comp.end(), a) - comp.begin();
        b = lower_bound(comp.begin(), comp.end(), b) - comp.begin();
        point[a].push_back({b, 0});
        point[b].push_back({a, 1});
        seg.update(a, b, 1);
        // cout<<a<<' '<<b<<endl;
    }
    ll ans = 0;
    ll cnt = 0;
    for (ll a=0;a<m;a++) {
        for (auto [b, t] : point[a]) {
            if (t==0) {
                cnt++;
                seg.update(a, b, -1);
            }
        }
        // cout<<a<<' '<<cnt<<' '<<seg.query(a+1, m-1)<<endl;
        ans = max(ans, cnt+seg.query(a+1, m-1));
        for (auto [b, t] : point[a]) {
            if (t==1) {
                cnt--;
            }
        }
    }
    cout<<ans<<endl;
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
