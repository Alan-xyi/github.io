#include<bits/stdc++.h>
using namespace std;
int main() {
    int N;
    scanf("%d", &N);
    vector<int> P(N + 1, 0);
    vector<vector<int>> children(N + 1);
    for(int i = 2; i <= N; ++i) {
        scanf("%d", &P[i]);
        children[P[i]].push_back(i);
    }
    vector<long long> V(N + 1, 0);
    for(int i = 1; i <= N; ++i) scanf("%lld", &V[i]);
    for(int i = 1; i <= N; ++i) {
        long long sum_child = 0;
        for(int c : children[i]) sum_child += V[c];
        if(V[i] < sum_child) { printf("No\n"); return 0; }
    }
    printf("Yes\n");
    return 0;
}
