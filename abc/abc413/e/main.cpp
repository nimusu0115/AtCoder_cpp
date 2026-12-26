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

// 繰り返し二乗法で a の b 乗を O(log b) で返す。前提: b >= 0、結果はlong long内。
ll pw(ll a,ll b){
    assert(b >= 0);
    ll res = 1;
    while(b > 0){
        if(b & 1) res *= a;
        b >>= 1;
        if(b > 0) a *= a;
    }
    return res;
}

vector<int> solve(vector<int> P){
    int N = P.size();
    if(N == 1) return P;
    vector<int> P1(N / 2),P2(N / 2);
    rep(i,N / 2){
        P1[i] = P[i];
        P2[i] = P[i + N / 2];
    }

    int m1 = inf,m2 = inf;
    rep(i,N / 2){
        chmin(m1,P[i]);
        chmin(m2,P[i + N / 2]);
    }
    vector<int> res(N),res1,res2;
    res1 = solve(P1);
    res2 = solve(P2);
    if(m1 < m2){
        rep(i,N / 2){
            res[i] = res1[i];
            res[i + N / 2] = res2[i];
        }
    }
    else{
        rep(i,N / 2){
            res[i] = res2[i];
            res[i + N / 2] = res1[i];
        }
    }
    return res;
}

int main() {
    int T;
    cin >> T;
    while(T > 0){
        T--;

        int N;
        cin >> N;

        vector<int> P(pw(2,N));
        rep(i,pw(2,N)) cin >> P[i];
        vector<int> ans = solve(P);
        rep(i,pw(2,N)){
            cout << ans[i];
            if(i != pw(2,N) - 1) cout << " ";
        }
        cout << endl;
    }
}