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
    function<ll(ll)> dig = [&dig](ll x) {
        if (x<=9) return x;
        ll s = 0;
        while (x) {
            s += x%10;
            x /= 10;
        }
        return dig(s);
    };
    ll k, m; cin>>k>>m;
    m = dig(m);
    ll x=0, y=0;
    ll t = 1;
    for (i=0;i<min(12LL, k);i++) {
        if (i%4==0) y += t;
        if (i%4==1) x += t;
        if (i%4==2) y -= t;
        if (i%4==3) x -= t;
        t = dig(t*m);
    }
    k -= min(12LL, k);
    k %= 12;
    for (i=0;i<k;i++) {
        if (i%4==0) y += t;
        if (i%4==1) x += t;
        if (i%4==2) y -= t;
        if (i%4==3) x -= t;
        t = dig(t*m);
    }
    cout<<x<<' '<<y<<endl;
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
