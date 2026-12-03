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

#include <bits/extc++.h>
using namespace __gnu_pbds;
using pbds = tree<pll, null_type, less<>, rb_tree_tag, tree_order_statistics_node_update>;

void solve(ll tc) {
    ll i, j;
    ll n; cin>>n;
    vl arr(n); cin>>arr;
    vp pos(n);
    for (i=0;i<n;i++)
        pos[i] = {arr[i], i};
    sort(pos.rbegin(), pos.rend());
    ll ans = 0;
    pbds t;
    for (i=0;i<n;i++) {
        auto [x, idx] = pos[i];
        ll idx2 = t.order_of_key({idx, -1});
        ll mn = INF;
        if (idx2) mn = min(mn, t.find_by_order(idx2-1)->second-x);
        if (idx2<t.size()) mn = min(mn, t.find_by_order(idx2)->second-x);
        if (mn==INF) mn=0;
        ans += mn;
        // cout<<idx<<' '<<x<<' '<<mn<<endl;
        t.insert({idx, x});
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
