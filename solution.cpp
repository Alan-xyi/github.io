#include <bits/stdc++.h>
using namespace std;

const int P = 998244353;

long long g(long long x, long long y) {
    if (x < y) swap(x, y);
    if (x == 0) return 0;
    int p = 63 - __builtin_clzll(x);
    if (y >= (1LL << p)) {
        return (1LL << (p + 1)) - 1;
    }
    return (1LL << p) + g(x - (1LL << p), y);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    
    vector<pair<long long, long long>> q;
    long long r = 0;
    
    for (int i = n - 1; i >= 0; i--) {
        vector<pair<long long, long long>> u;
        u.push_back({a[i], 1});
        for (auto &[v, c] : q) {
            long long w = g(a[i], v);
            u.push_back({w, c});
        }
        
        vector<pair<long long, long long>> b;
        for (auto &[v, c] : u) {
            if (!b.empty() && b.back().first == v) {
                b.back().second += c;
            } else {
                b.push_back({v, c});
            }
        }
        
        for (auto &[v, c] : b) {
            r = (r + (v % P) * (c % P)) % P;
        }
        
        q = move(b);
    }
    
    cout << r << endl;
    return 0;
}
