#include<bits/stdc++.h>
using namespace std;
const int N = 200005;
const int MOD = 1e9 + 7;
int a[N];
long long dp[N];
long long left_res[N];
long long right_res[N];
long long left_sum[N];
long long right_sum[N];
int n, m;
void solve(int l, int r) {
    if (l > r) {
        for (int i = 1; i <= m; i++) {
            dp[i] = 1;
        }
        return;
    }
    
    if (l == r) {
        for (int i = 1; i <= m; i++) {
            dp[i] = 1;
        }
        return;
    }
    
    int max_pos = l;
    for (int i = l + 1; i <= r; i++) {
        if (a[i] > a[max_pos]) {
            max_pos = i;
        }
    }
    
    bool has_left = (max_pos > l);
    bool has_right = (max_pos < r);
    
    if (has_left) {
        solve(l, max_pos - 1);
        for (int i = 1; i <= m; i++) {
            left_res[i] = dp[i];
        }
    }
    
    if (has_right) {
        solve(max_pos + 1, r);
        for (int i = 1; i <= m; i++) {
            right_res[i] = dp[i];
        }
    }
    
    if (has_left) {
        left_sum[0] = 0;
        for (int i = 1; i <= m; i++) {
            left_sum[i] = (left_sum[i - 1] + left_res[i]) % MOD;
        }
    } else {
        left_sum[0] = 0;
        for (int i = 1; i <= m; i++) {
            left_sum[i] = 1;
        }
    }
    
    if (has_right) {
        right_sum[0] = 0;
        for (int i = 1; i <= m; i++) {
            right_sum[i] = (right_sum[i - 1] + right_res[i]) % MOD;
        }
    } else {
        right_sum[0] = 0;
        for (int i = 1; i <= m; i++) {
            right_sum[i] = 1;
        }
    }
    
    for (int i = 1; i <= m; i++) {
        dp[i] = left_sum[i - 1] * right_sum[i] % MOD;
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
        }
        
        solve(1, n);
        
        long long ans = 0;
        for (int i = 1; i <= m; i++) {
            ans = (ans + dp[i]) % MOD;
        }
        cout << ans << "\n";
    }
    return 0;
}