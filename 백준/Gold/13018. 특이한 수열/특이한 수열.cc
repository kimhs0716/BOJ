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

ll check(vl &arr) {
    ll n = arr.size();
    ll cnt = 0;
    for (ll i=0;i<n;i++)
        if (gcd(i+1, arr[i])>1) cnt++;
    return cnt;
}

void solve(ll tc) {
    ll i, j;
    ll n, k; cin>>n>>k;
    if (k==n) {
        cout<<"Impossible\n";
        return;
    }
    vl ans(n);
    iota(ans.begin(), ans.end(), 1);
    ll diff = n-1-k;
    if (diff&1) swap(ans[0], ans[1]);
    for (i=0;i<diff/2;i++)
        swap(ans[n-2*i-1], ans[n-2*i-2]);
    for (auto x : ans) cout<<x<<' '; cout<<endl;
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
