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

void solve(ll tc) {
    ll i, j;
    ll n, c; cin>>n>>c;
    vl arr(n); cin>>arr;
    ll q; cin>>q;
    vector<array<ll, 4>> query(q);
    ll bs = max<ll>(1, n/sqrtl(q));
    i=0;
    for (auto &[B, R, L, idx] : query) {
        cin>>L>>R;
        --L; --R;
        B = L/bs;
        idx = i++;
    }
    sort(query.begin(), query.end());
    ll l=0, r=0;
    vl freq(c+1);
    freq[arr[0]] = 1;
    vl cnt(n+1);
    cnt[1] = 1;
    cnt[0] = c-1;
    vl ans(q), X(n+1);
    X[1] = arr[0];
    ll mx = 1;
    auto update = [&](ll x, ll v) {
        ll &f = freq[x];
        if (--cnt[f] == 0 && f==mx)
            mx--;
        if (f) X[f] ^= x;
        f += v;
        cnt[f]++;
        mx = max(f, mx);
        if (f) X[f] ^= x;
    };
    for (auto [B, R, L, idx] : query) {
        while (L<l) update(arr[--l], 1);
        while (r<R) update(arr[++r], 1);
        while (l<L) update(arr[l++], -1);
        while (R<r) update(arr[r--], -1);
        ans[idx] = (mx*2 > R-L+1 ? X[mx] : 0);
    }
    for (auto x : ans) {
        if (x) cout<<"yes "<<x<<endl;
        else cout<<"no\n";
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
