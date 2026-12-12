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

struct BIT{
    vector<ll> bit;
    ll N;
    
    BIT(int size) {
        N = size;
        bit.assign(N,0);
    }
    
    void add(ll a, ll v) {
        for(int i = a;i <= N; i += i & -i) bit[i] += v;
    }
    
    ll sum(ll a) {
        ll res = 0;
        for (int i = a; i > 0; i -= i & -i) res += bit[i];
        return res;
    }
};

ll solve(vector<ll> &A,ll x){
    ll N = A.size();
    vector<ll> S(N + 1,0),SS(N + 1,0);
    rep(i,N) S[i + 1] = A[i];
    onerep(i,N){
        S[i] += S[i - 1] - x;
    }
    SS = S;
    sort(ALL(SS));

    ll res = 0;
    BIT bit = BIT(N + 10);
    for(int i = N;i >= 0;i--){
        int id = lower_bound(ALL(SS),S[i]) - SS.begin() + 1;
        if(i != N) res += N - i - bit.sum(id - 1);
        bit.add(id,1);
    }

    return res;
}

int main() {
    ll N,K;
    cin >> N >> K;
    vector<ll> A(N);
    rep(i,N) cin >> A[i];

    ll ok = 0,ng = inf,X = N * (N + 1) / 2;
    while(ng - ok > 1){
        ll m = (ok + ng) / 2;
        if(X - K + 1 <= solve(A,m)) ok = m;
        else ng = m;
    }

    cout << ok << endl;
}