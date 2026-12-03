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

struct SEG {
    struct Node {
        ll l, r, all, best;
    };
    Node merge(const Node &a, const Node &b) {
        ll l = max(a.l, a.all+b.l);
        ll r = max(b.r, b.all+a.r);
        ll all = a.all + b.all;
        ll best = max({a.best, b.best, a.r+b.l});
        return {l, r, all, best};
    }
    ll n;
    vector<Node> seg;
    SEG(ll n) : n(n), seg(n<<2, {-INF, -INF, 0, -INF}) {}
    void update(ll i, ll l, ll r, ll tar, ll val) {
        if (l==r) {
            seg[i] = {val, val, val, val};
            return;
        }
        ll m = (l+r)>>1;
        if (tar <= m) update(i<<1, l, m, tar, val);
        else update(i<<1|1, m+1, r, tar, val);
        seg[i] = merge(seg[i<<1], seg[i<<1|1]);
    }
    void update(ll tar, ll val) {
        update(1, 0, n-1, tar, val);
    }
};

void solve(ll tc) {
    ll i, j;
    ll n; cin>>n;
    vl arr(n); cin>>arr;
    ll mx = *max_element(arr.begin(), arr.end());
    if (mx<0) {
        cout<<mx<<endl;
        return;
    }
    ll ans = 0;
    ll s = n/2, step = n+1;
    ll c = 0;
    while (true) {
        SEG seg(n);
        ll cur = c;
        ll ss = s, st = step;
        while (true) {
            // cout<<"=====\n";
            for (i=ss;i<n;i+=st) {
                // cout<<i<<' '<<arr[cur]<<endl;
                seg.update(i, arr[cur++]);
            }
            ans = max(ans, seg.seg[1].best);
            if (ss==0) break;
            ss >>= 1;
            st >>= 1;
        }
        if (s==0) break;
        s >>= 1;
        step >>= 1;
        c = c<<1|1;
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
