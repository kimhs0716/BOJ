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
    for (auto &x : arr)
        is>>x;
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
    ll n; cin>>n;
    vvl adj(n), rev(n);
    for (i=0;i<n;i++) {
        ll x, y; cin>>x>>y;
        adj[i].push_back(x-1);
        adj[i].push_back(y-1);
        rev[x-1].push_back(i);
        rev[y-1].push_back(i);
    }
    vvl reached(n);
    vl vis(n);
    function<void(ll, ll)> dfs1 = [&](ll u, ll s) {
        if (u != s) reached[u].push_back(s);
        for (ll v : adj[u]) {
            if (vis[v]) continue;
            vis[v] = 1;
            dfs1(v, s);
        }
    };
    for (i=0;i<n;i++) {
        fill(vis.begin(), vis.end(), 0LL);
        dfs1(i, i);
    }
    function<void(ll, ll, unordered_set<ll>&)> dfs2 = [&](ll u, ll ban, unordered_set<ll> &s) {
        s.insert(u);
        for (ll v : rev[u]) {
            if (v==ban) continue;
            if (s.count(v)) continue;
            dfs2(v, ban, s);
        }
    };
    unordered_set<ll> r1, r2;
    for (i=0;i<n;i++) {
        r1.clear();
        r2.clear();
        dfs2(adj[i][0], i, r1);
        dfs2(adj[i][1], i, r2);
        // cout<<"=== "<<i+1<<" ===\n";
        // for (auto x : reached[i]) cout<<x+1<<' '; cout<<endl;
        // for (auto x : r1) cout<<x+1<<' '; cout<<endl;
        // for (auto x : r2) cout<<x+1<<' '; cout<<endl;
        bool flag = false;
        for (ll j : reached[i])
            if (r1.count(j) && r2.count(j))
                flag = true;
        cout<<(flag?'Y':'N');
    }
    cout<<endl;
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
