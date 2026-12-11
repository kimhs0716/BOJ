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

ll modpow(ll n, ll k, ll m) {
    ll ret = 1;
    while (k) {
        if (k&1) ret = ret * n % m;
        n = n * n % m;
        k >>= 1;
    }
    return ret;
}

void solve(ll tc) {
    ll i, j;
    ll inv[2001];
    for (i=1;i<2001;i++) {
        inv[i] = modpow(i, MOD-2, MOD);
    }
    ll n; cin>>n;
    map<pll, ll> dp;
    function<ll(ll, ll)> f = [&dp, &f, &inv](ll n, ll k) {
        if (n<k || k<0) return 0LL;
        if (n==1) return 1LL;
        if (n==k) return n;
        if (dp.count({n, k})) return dp[{n, k}];
        ll &ret = dp[{n, k}];
        ret = 1 + k*inv[2*n-k]%MOD*f(n-1, k-1)%MOD;
        ret += (2*n-2*k)*inv[2*n-k]%MOD*(f(n-1, k)*inv[2*n-k-1]%MOD + k*inv[2*n-k-1]%MOD*(1+f(n-1, k))%MOD + 2*(n-k-1)*inv[2*n-k-1]%MOD*f(n, k+2)%MOD)%MOD;
        ret %= MOD;
        return ret;
    };
    cout<<f(n, 0)<<endl;
    // for (auto [p, t] : dp)
    //     cout<<p.first<<' '<<p.second<<' '<<t<<endl;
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
