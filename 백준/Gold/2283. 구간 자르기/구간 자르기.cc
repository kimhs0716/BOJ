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
    ll n, k; cin>>n>>k;
    vl in(1000001), out(1000001);
    for (i=0;i<n;i++) {
        ll a, b; cin>>a>>b;
        in[a]++;
        out[b]++;
    }
    ll l=0, r=0;
    ll sum = 0, cnt_l = 0, cnt_r = 0;
    while (l<1000001) {
        while (sum < k && r < 1000001) {
            cnt_r -= out[r];
            cnt_r += in[r];
            sum += cnt_r;
            r++;
        }
        if (sum==k) {
            cout<<l<<' '<<r<<endl;
            return;
        }
        cnt_l -= out[l];
        cnt_l += in[l];
        sum -= cnt_l;
        l++;
    }
    cout<<"0 0\n";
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
