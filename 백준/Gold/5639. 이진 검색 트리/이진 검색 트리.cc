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
    vector<tlll> node;
    ll x; cin>>x;
    node.push_back({x, -1, -1});
    while (cin>>x) {
        ll cur = 0;
        while (true) {
            if (node[cur][0] < x) {
                if (node[cur][2] == -1) {
                    node[cur][2] = node.size();
                    node.push_back({x, -1, -1});
                    break;
                }
                cur = node[cur][2];
            }
            else {
                if (node[cur][1] == -1) {
                    node[cur][1] = node.size();
                    node.push_back({x, -1, -1});
                    break;
                }
                cur = node[cur][1];
            }
        }
    }
    function<void(ll)> dfs = [&](ll cur) {
        if (node[cur][1] != -1) dfs(node[cur][1]);
        if (node[cur][2] != -1) dfs(node[cur][2]);
        cout<<node[cur][0]<<endl;
    };
    dfs(0);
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
