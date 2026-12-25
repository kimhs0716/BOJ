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
    vvl mat(n);
    vl cand(n);
    iota(cand.begin(), cand.end(), 0);
    vl nc;
    while (cand.size()>1) {
        nc.clear();
        for (i=0;i+1<cand.size();i+=2) {
            cout<<"? "<<cand[i]<<' '<<cand[i+1]<<endl<<flush;
            char res; cin>>res;
            ll w=cand[i], l=cand[i+1];
            if (res=='>') swap(w, l);
            nc.push_back(w);
            mat[w].push_back(l);
        }
        if (cand.size()&1) nc.push_back(cand.back());
        swap(nc, cand);
    }
    cand.swap(mat[cand[0]]);
    while (cand.size()>1) {
        nc.clear();
        for (i=0;i+1<cand.size();i+=2) {
            cout<<"? "<<cand[i]<<' '<<cand[i+1]<<endl<<flush;
            char res; cin>>res;
            ll w=cand[i], l=cand[i+1];
            if (res=='>') swap(w, l);
            nc.push_back(w);
        }
        if (cand.size()&1) nc.push_back(cand.back());
        swap(nc, cand);
    }
    cout<<"! "<<cand[0]<<endl;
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
