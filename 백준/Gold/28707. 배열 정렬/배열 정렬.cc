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
    vl arr(n);
    for (auto &x : arr) cin>>x;
    vl s(arr);
    sort(s.begin(), s.end());
    ll m; cin>>m;
    vector<tlll> edges(m);
    for (auto &[l, r, c] : edges) {
        cin>>l>>r>>c;
        --l; --r;
    }
    priority_queue<pair<ll, vl>, vector<pair<ll, vl>>, greater<>> pq;
    map<vl, ll> dist;
    pq.push({0, arr});
    dist[arr] = 0;
    while (pq.size()) {
        auto [d, a] = pq.top();
        // cout<<a<<' '<<d<<endl;
        pq.pop();
        if (a == s) {
            cout<<d<<endl;
            return;
        }
        for (auto [l, r, c] : edges) {
            swap(a[l], a[r]);
            if (dist.count(a)==0 || dist[a]>d+c) {
                dist[a] = d+c;
                pq.push({d+c, a});
            }
            swap(a[l], a[r]);
        }
    }
    cout<<"-1\n";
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
