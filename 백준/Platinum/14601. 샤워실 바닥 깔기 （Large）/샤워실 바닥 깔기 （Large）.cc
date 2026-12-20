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

void solve(ll tc) {
    ll i, j;
    ll n; cin>>n;
    ll r, c; cin>>c>>r;
    ll sz = 1<<n;
    r = sz-r; --c;
    vvl arr(sz, vl(sz));
    arr[r][c] = -1;
    ll cur = 0;
    function<void(ll, ll, ll, ll, ll)> f = [&](ll rr, ll cc, ll s, ll dr, ll dc) {
        if (s == 1) return;
        ll h = s>>1;
        cur++;
        if (dr < rr+h) {
            if (dc < cc+h) {
                arr[rr+h][cc+h] = cur;
                arr[rr+h-1][cc+h] = cur;
                arr[rr+h][cc+h-1] = cur;
                f(rr, cc, h, dr, dc);
                f(rr+h, cc, h, rr+h, cc+h-1);
                f(rr, cc+h, h, rr+h-1, cc+h);
                f(rr+h, cc+h, h, rr+h, cc+h);
            }
            else {
                arr[rr+h][cc+h] = cur;
                arr[rr+h][cc+h-1] = cur;
                arr[rr+h-1][cc+h-1] = cur;
                f(rr, cc, h, rr+h-1, cc+h-1);
                f(rr+h, cc, h, rr+h, cc+h-1);
                f(rr, cc+h, h, dr, dc);
                f(rr+h, cc+h, h, rr+h, cc+h);
            }
        }
        else {
            if (dc < cc+h) {
                arr[rr+h][cc+h] = cur;
                arr[rr+h-1][cc+h] = cur;
                arr[rr+h-1][cc+h-1] = cur;
                f(rr, cc, h, rr+h-1, cc+h-1);
                f(rr+h, cc, h, dr, dc);
                f(rr, cc+h, h, rr+h-1, cc+h);
                f(rr+h, cc+h, h, rr+h, cc+h);
            }
            else {
                arr[rr+h-1][cc+h-1] = cur;
                arr[rr+h-1][cc+h] = cur;
                arr[rr+h][cc+h-1] = cur;
                f(rr, cc, h, rr+h-1, cc+h-1);
                f(rr+h, cc, h, rr+h, cc+h-1);
                f(rr, cc+h, h, rr+h-1, cc+h);
                f(rr+h, cc+h, h, dr, dc);
            }
        }
    };
    f(0, 0, sz, r, c);
    for (auto &v : arr) {
        for (auto x : v) cout<<x<<' ';
        cout<<endl;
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
