#include<bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;
using mint = modint998244353;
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
    int T;
    cin >> T;

    while(T > 0){
        T--;

        int N;
        cin >> N;

        vector<ll> A(N),B(N);
        rep(i,N) cin >> A[i] >> B[i];

        vector<vector<ll>> AB(N,vector<ll>(3));
        rep(i,N) AB[i] = {A[i] - B[i],A[i],B[i]};
        sort(ALL(AB));
        reverse(ALL(AB));
        rep(i,N) A[i] = AB[i][1],B[i] = AB[i][2];

        ll m = llinf;
        rep(i,N) chmin(m,A[i]);

        ll ans = llinf;
        ll res = 0;
        rep(i,N) res += A[i];
        chmin(ans,res);

        rep(i,N){
            res += B[i] - A[i];
            chmin(ans,res + m * max(0,2 * (i + 1) - N));
        }

        cout << ans << endl;
    }
}