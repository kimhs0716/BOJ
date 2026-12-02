//#include <bits/stdc++.h>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm> // sort
#include <numeric>
#include <utility> // pair

#define endl '\n'
#define FASTIO ios::sync_with_stdio(0), cin.tie(0), cout.tie(0)

void _init() {

}

using namespace std;

using ll = long long int;
using vl = vector<ll>;
using pll = pair<ll, ll>;

constexpr ll MOD = 1e9 + 7;
constexpr ll MAX = 4'000'001;

ll gcd(ll a, ll b) {
    if (a > b) swap(a, b);
    ll r = a % b;
    while (r != 0) {
        r = a % b;
        a = b;
        b = r;
    }
    return a;
}

int main() {
    FASTIO;
    _init();

    ll n; cin >> n;
    vl arr(n), diff(n - 1);
    for (ll &i: arr) cin >> i;
    sort(arr.begin(), arr.end());
    for (ll i = 0; i < n - 1; i++) {
        diff[i] = arr[i + 1] - arr[i];
    }
    ll g = diff[0];
    for (ll i = 1; i < n - 1; i++) {
        g = gcd(g, diff[i]);
    }

    vl ans;
    ans.push_back(g);
    for (ll i = 2; i * i <= g; i++) {
        if (g % i == 0) {
            ans.push_back(i);
            ans.push_back(g / i);
            if (i * i == g) ans.pop_back();
        }
    }
    sort(ans.begin(), ans.end());
    for (auto i: ans) cout << i << " ";

    return 0;
}
