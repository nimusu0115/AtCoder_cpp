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

// 非負整数 x を a 進数で表したときの桁数を返す。0は1桁として扱う。
// 前提: a >= 2。
int keta(ll x,int a){
    assert(x >= 0 && a >= 2);
    if(x == 0) return 1;
    int k = 0;
    while(x > 0){
        x /= a;
        k++;
    }
    return k;
}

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

int main() {
    int T;
    cin >> T;
    while(T > 0){
        T--;

        ll N,M;
        cin >> N >> M;

        mint ans = 0;
        int k = keta(N,10);
        onerep(i,k){
            ll c = 1;
            rep(j,i) c = (c * 10) % M;
            c = (c + M - 1) % M;
            ll g = gcd(c,M);
            ll m = M / g;
            mint Noverm = N / m;
            mint p;
            if(i == k) p = N - (pw(10,i - 1) - 1);
            else p = pw(10,i) - pw(10,i - 1);
            ans += Noverm * p;
        }

        cout << ans.val() << endl;
    }
} 