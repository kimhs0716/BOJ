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
    ll n, m; cin>>n>>m;
    vvp adj(n);
    auto check = [&]() {
        vl color(n, -1);
        vl st;
        for (ll i=0;i<n;i++) {
            if (color[i] == -1) {
                color[i] = 0;
                st.push_back(i);
                while (st.size()) {
                    ll cur = st.back();
                    st.pop_back();
                    for (auto [nxt, w] : adj[cur]) {
                        if (color[nxt] == -1) {
                            color[nxt] = color[cur] ^ w;
                            st.push_back(nxt);
                        }
                        else if (color[nxt] != (color[cur]^w))
                            return false;
                    }
                }
            }
        }
        return true;
    };
    for (i=0;i<m;i++) {
        ll u, v; char ch;
        cin>>u>>v>>ch;
        --u; --v;
        adj[u].push_back({v, (ch=='L')});
        adj[v].push_back({u, (ch=='L')});
        if (!check()) {
            break;
        }
    }
    cout<<i<<endl;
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
