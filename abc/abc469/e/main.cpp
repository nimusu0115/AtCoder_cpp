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

// 非負の配列で、区間和が K 以上となる最小の r。O(N)。
vector<int> right_sum_at_least(const vector<ll>& A,ll K){
    int N = A.size();
    vector<int> R(N);
    int r = 0;
    ll sum = 0;
    for(int l = 0;l < N;l++){
        // A[r] を足すと初めて K 以上になる位置で止める。
        while(r < N && A[r] < K - sum){
            sum += A[r];
            r++;
        }
        if(r == N) R[l] = l;
        else R[l] = r + 1;

        if(l == r) r++;
        else sum -= A[l];
    }
    return R;
}

int main() {
    int N,K;
    cin >> N >> K;
    string S;
    cin >> S;

    vector<ll> s(N,0);
    rep(i,N) if(S[i] == 'o') s[i] = 1;

    auto R = right_sum_at_least(s,K);

    double ng = 1.0,ok = 0.0;
    while(ng - ok > 0.0000001){
        double m = (ok + ng) / 2;
        vector<double> C(N + 1,0),D(N + 1,1);
        rep(i,N) C[i + 1] = C[i] + s[i] - m;
        D[N] = C[N];
        rrep(i,N) D[i] = max(D[i + 1],C[i]);
        bool flg = false;
        rep(L,N){
            if(R[L] == L) continue;
            if(C[L] <= D[R[L]]) flg = true;
        }
        if(flg) ok = m;
        else ng = m;
    }

    cout << fixed << setprecision(15) << ok << endl;
}