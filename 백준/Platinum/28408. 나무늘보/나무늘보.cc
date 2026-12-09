#include <bits/stdc++.h>

#pragma GCC optimize("O3,unroll-loops")

using namespace std;

// using ll = long long;
using ll = int;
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

// constexpr ll MOD = 1e9+7;
constexpr ll MOD = 998'244'353;
// constexpr ll INF = 4e18;
constexpr ld eps = 1e-8;

void preprocess() {
    ll i, j;
}

void solve(ll tc) {
    ll i, j;
    ll n; cin>>n;
    vl pre(n), post(n);
    for (auto &x : pre) cin>>x;
    for (auto &x : post) cin>>x;
    vl pre_pos(n+1), post_pos(n+1);
    for (i=0;i<n;i++) {
        pre_pos[pre[i]] = i;
        post_pos[post[i]] = i;
    }
    function<long long(ll, ll, ll)> f = [&](ll l1, ll l2, ll len) {
        ll r1 = l1+len-1;
        ll r2 = l2+len-1;
        // cout<<l1<<' '<<r1<<' '<<l2<<' '<<r2<<endl;
        if (l1>=r1) return 1LL;
        ll root = pre[l1];
        if (root != post[r2]) return 0LL;
        ll pre_li = l1+1;
        ll post_li = post_pos[pre[pre_li]];
        ll post_ri = r2-1;
        ll pre_ri = pre_pos[post[post_ri]];
        if (pre[pre_li] == post[post_ri]) return 2LL * f(l1+1, l2, r1-l1) % MOD;
        return 1LL * f(pre_li, l2, pre_ri-pre_li) * f(pre_ri, post_li+1, post_ri-post_li) % MOD;
    };
    cout<<f(0, 0, n)<<endl;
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
