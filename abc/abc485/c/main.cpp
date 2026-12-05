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
    int N;
    cin >> N;
    vector<int> C(N);
    rep(i,N) cin >> C[i];

    vector<ll> ans1(N),ans2(N);
    rep(i,N){
        if(i == 0){
            ans1[i] = inf;
            continue;
        }
        if(C[i - 1] == C[i]) ans1[i] = ans1[i - 1] + 1;
        else ans1[i] = 1;
    }

    rrep(i,N){
        if(i == N - 1){
            ans2[i] = inf;
            continue;
        }
        if(C[i + 1] == C[i]) ans2[i] = ans2[i + 1] + 1;
        else ans2[i] = 1;
    }

    rep(i,N){
        cout << min(ans1[i],ans2[i]);
        if(i != N - 1) cout << " ";
    }
    cout << endl;
}