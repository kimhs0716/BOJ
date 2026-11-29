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
    auto dist = [](ll x, ll y) {
        return x*x + y*y;
    };
    ll n; cin>>n;
    vp arr(n);
    for (auto &[x, y] : arr)
        cin>>x>>y;
    sort(arr.begin(), arr.end());
    ll d = INF;
    multiset<pll> s;
    ll idx = 0;
    for (i=0;i<n;i++) {
        auto [x, y] = arr[i];
        while (true) {
            ll dx = x-arr[idx].first;
            if (dx*dx > d)
                s.erase(s.find({arr[idx].second, arr[idx].first}));
            else break;
            idx++;
        }
        auto it = s.lower_bound({y, -INF});
        for (j=0;j<3;j++) {
            if (it == s.begin()) break;
            it--;
        }
        for (j=0;j<7;j++) {
            if (it == s.end()) break;
            auto [yy, xx] = *it;
            d = min(d, dist(x-xx, y-yy));
            it++;
        }
        s.insert({y, x});
    }
    cout<<d<<endl;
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
