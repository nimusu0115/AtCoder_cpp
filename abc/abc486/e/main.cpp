//Library source:
//https://github.com/nimusu0115/AtCoder_cpp

#include<bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;
using mint = modint998244353;
#define ll long long
#define rep(i,n) for(ll i = 0;i < n;i++)
#define rrep(i,n) for(ll i = n - 1;i >= 0;i--)
#define onerep(i,n) for(ll i = 1;i <= n;i++)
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

        int N,M;
        cin >> N >> M;

        vector<ll> U(M),V(M),C(M);
        rep(i,M) cin >> U[i] >> V[i] >> C[i];
        vector<vector<ll>> CUV(M,vector<ll>(3));
        rep(i,M) CUV[i][0] = C[i],CUV[i][1] = U[i] - 1,CUV[i][2] = V[i] - 1;
        sort(ALL(CUV));

        vector<ll> ans(N,0);
        unordered_map<int,ll> m;
        rep(i,M){
            if(i != 0){
                if(CUV[i][0] != CUV[i - 1][0]){
                    for(auto v : m) chmax(ans[v.first],v.second);
                    m.clear();
                }
            }
            chmax(m[CUV[i][2]],ans[CUV[i][1]] + CUV[i][0]);
            chmax(m[CUV[i][1]],ans[CUV[i][2]] + CUV[i][0]);
        }
        for(auto v : m) chmax(ans[v.first],v.second);
        m.clear();

        ll ANS = 0;
        rep(i,N) chmax(ANS,ans[i]);
        cout << ANS << endl;
    }       
}