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
    ld x1, y1, r1, x2, y2, r2;
    cin>>x1>>y1>>r1;
    cin>>x2>>y2>>r2;
    ld d = sqrtl((x1-x2)*(x1-x2)+(y1-y2)*(y1-y2));
    ld ans = 0;
    const ld pi = acos(-1.L);
    if (d >= r1+r2) {
        ans = 0;
    }
    else if (d <= abs(r1-r2)) {
        ld r = min(r1, r2);
        ans = pi * r * r;
    }
    else {
        ld a = acos((d*d+r1*r1-r2*r2)/(2*d*r1));
        ld b = acos((d*d+r2*r2-r1*r1)/(2*d*r2));
        ans = r1*r1*(a-sin(a)*cos(a)) + r2*r2*(b-sin(b)*cos(b));
    }
    cout<<fixed<<setprecision(3);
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
