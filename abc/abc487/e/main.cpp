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

// aのb乗をmodで割った余りを繰り返し二乗法で返す。
// 計算量は O(log b)。前提: b >= 0、mod >= 1。
ll modpow(ll a,ll b,ll mod){
    assert(b >= 0 && mod >= 1);
    a %= mod;
    if(a < 0) a += mod;

    ll res = 1 % mod;
    while(b > 0){
        if(b & 1) res = static_cast<ll>((__int128)res * a % mod);
        a = static_cast<ll>((__int128)a * a % mod);
        b >>= 1;
    }
    return res;
}

int main() {
    ll a,b,k;
    mint A,B,K;
    cin >> a >> b >> k;
    A = mint(a),B = mint(b),K = mint(k);

    if(a % 2 == 0 || a % 5 == 0){
        cout << -1 << endl;
        return 0;
    }

    ll cycA,cycB;
    ll nine = 9;
    onerep(i,1000010){
        if(nine % a == 0){
            cycA = i;
            break;
        }
        nine = (nine * 10 + 9) % a;
    }

    nine = 9;
    if(b % 2 == 0 || b % 5 == 0){
        cout << (mint(10).pow(k * cycA) - 1).val() << endl;
        return 0;
    }

    onerep(i,1000010){
        if(nine % b == 0){
            cycB = i;
            break;
        }
        nine = (nine * 10 + 9) % b;
    }

    if(cycA % cycB == 0){
        cout << -1 << endl;
        return 0;
    }

    ll lcm = cycA / gcd(cycA,cycB) * cycB;
    ll m = lcm / cycA - 1;
    ll ans = (k - 1) / m * lcm + ((k - 1) % m + 1) * cycA;

    ll ANS = modpow(10,ans,998244353);
    ANS = (ANS + 998244353 - 1) % 998244353;

    //cout << ans << endl;
    cout << ANS << endl;

    //cout << cycA << " " << cycB << endl;
}