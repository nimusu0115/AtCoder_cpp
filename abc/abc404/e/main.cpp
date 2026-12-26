#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define rep(i,n) for(int i = 0;i < n;i++)
#define rrep(i,n) for(int i = n - 1;i >= 0;i--)
#define onerep(i,n) for(int i = 1;i <= n;i++)
#define ALL(a)  (a).begin(),(a).end()
const int inf = 1<<30;
const ll llinf = 1LL<<60;
const double PI = 3.141592653589;
template<class T> void chmax(T& a,T b){ if(a < b) a = b;}
template<class T> void chmin(T& a,T b){ if(a > b) a = b;}

int main() {
    int N;
    cin >> N;
    vector<int> C(N),A(N),dp(N,inf);
    onerep(i,N - 1) cin >> C[i];
    onerep(i,N - 1) cin >> A[i];

    dp[0] = 0;
    rep(i,N){
        if(i == 0) continue;
        for(int j = i - C[i];j < i;j++){
            chmin(dp[i],dp[j] + 1);
        }
    }
    int ans = 0;
    cout << ans << endl;
}