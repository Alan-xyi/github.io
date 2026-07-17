#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

long long f2(long long x, long long y) {
    if (x < y) swap(x, y);
    if (x == 0) return 0;
    int p = 63 - __builtin_clzll(x);
    if (y >= (1LL << p)) {
        return (1LL << (p + 1)) - 1;
    }
    return (1LL << p) + f2(x - (1LL << p), y);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    
    vector<pair<long long, long long>> nxt;
    long long ans = 0;
    
    for (int i = n - 1; i >= 0; i--) {
        vector<pair<long long, long long>> cur;
        cur.push_back({a[i], 1});
        for (auto &[v, c] : nxt) {
            long long w = f2(a[i], v);
            cur.push_back({w, c});
        }
        
        // compress
        vector<pair<long long, long long>> comp;
        for (auto &[v, c] : cur) {
            if (!comp.empty() && comp.back().first == v) {
                comp.back().second += c;
            } else {
                comp.push_back({v, c});
            }
        }
        
        for (auto &[v, c] : comp) {
            ans = (ans + (v % MOD) * (c % MOD)) % MOD;
        }
        
        nxt = move(comp);
    }
    
    cout << ans << endl;
    return 0;
}
