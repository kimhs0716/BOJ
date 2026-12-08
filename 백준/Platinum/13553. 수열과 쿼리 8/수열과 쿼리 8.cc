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

struct FW {
    ll n;
    vl fw;
    FW(ll n) : n(n), fw(n+1) {}
    void update(ll i,ll val) {
        for (++i;i<=n;i+=i&-i) fw[i]+=val;
    }
    ll query(ll i) {
        ll ret=0;
        for (++i;i>0;i-=i&-i) ret+=fw[i];
        return ret;
    }
    ll query(ll l, ll r) {
        return query(r) - query(l-1);
    }
};

void solve(ll tc) {
    ll i, j;
    ll n, k; cin>>n>>k;
    vl arr(n); cin>>arr;
    ll q; cin>>q;
    vector<array<ll, 4>> query(q);
    ll bs = max<ll>(1, n/sqrt(q));
    for (i=0;i<q;i++) {
        auto &[B, R, L, idx] = query[i];
        cin>>L>>R;
        --L; --R;
        B = L / bs;
        idx = i;
    }
    sort(query.begin(), query.end());
    constexpr ll MAX = 100000;
    FW fw(MAX+1);
    ll l=0, r=-1;
    vl ans(q);
    ll cnt = 0;
    auto add = [&](ll x) {
        cnt += fw.query(max(0LL, x-k), min(MAX, x+k));
        fw.update(x, 1);
    };
    auto remove = [&](ll x) {
        fw.update(x, -1);
        cnt -= fw.query(max(0LL, x-k), min(MAX, x+k));
    };
    for (auto [B, R, L, idx] : query) {
        while (L<l) add(arr[--l]);
        while (r<R) add(arr[++r]);
        while (l<L) remove(arr[l++]);
        while (R<r) remove(arr[r--]);
        ans[idx] = cnt;
    }
    for (auto x : ans)
        cout<<x<<endl;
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
