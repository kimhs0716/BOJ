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

ll vis[101][101][256][4];
void solve(ll tc) {
    ll i, j;
    while (true) {
        ll r, c; cin>>r>>c;
        if (!r) break;
        vvl dir(r, vl(c));
        for (i=0;i<r;i++) {
            string s; cin>>s;
            for (j=0;j<c;j++) {
                ll &d = dir[i][j];
                if (s[j]=='N') d = 0;
                if (s[j]=='E') d = 1;
                if (s[j]=='S') d = 2;
                if (s[j]=='W') d = 3;
            }
        }
        ll k; cin>>k;
        ll total = 1LL<<k;
        vp box(k);
        for (auto &[rr, cc] : box) {
            cin>>rr>>cc;
            --rr; --cc;
        }
        for (i=0;i<r;i++)
            for (j=0;j<c;j++)
                for (ll m=0;m<total;m++)
                    for (ll t=0;t<4;t++)
                        vis[i][j][m][t] = INF;
        // vector vis(r, vector(c, vvl(total, vl(4, INF))));
        queue<tlll> q;
        q.push({0, 0, 0});
        ll time = 0;
        ll dr[] = {-1, 0, 1, 0};
        ll dc[] = {0, 1, 0, -1};
        while (q.size()) {
            ll sz = q.size();
            while (sz--) {
                auto [rr, cc, mask] = q.front();
                if (rr==r-1 && cc==c-1 && mask==total-1)
                    goto skip;
                // cout<<rr<<' '<<cc<<' '<<mask<<' '<<time<<endl;
                q.pop();
                if (vis[rr][cc][mask][(time+1)%4] == INF) {
                    vis[rr][cc][mask][(time+1)%4] = time+1;
                    q.push({rr, cc, mask});
                }
                ll d = (dir[rr][cc]+time)%4;
                ll nr = rr+dr[d];
                ll nc = cc+dc[d];
                if (nr<0 || nr>=r) continue;
                if (nc<0 || nc>=c) continue;
                for (i=0;i<k;i++)
                    if (box[i] == pll{nr, nc})
                        mask |= (1LL<<i);
                if (vis[nr][nc][mask][(time+1)%4] != INF) continue;
                vis[nr][nc][mask][(time+1)%4] = time+1;
                q.push({nr, nc, mask});
            }
            time++;
        }
        skip:
        auto &v = vis[r-1][c-1][total-1];
        cout<<*min_element(v, v+4)<<endl;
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
