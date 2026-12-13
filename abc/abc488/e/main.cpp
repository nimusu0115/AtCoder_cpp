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

// 1点加算と区間和を O(log N) で処理するFenwick Tree（BIT）。
// 外部から指定する添字は0-indexed。
struct FenwickTree{
    int N;
    vector<ll> bit;

    // 要素数 n、全要素0で初期化する。
    explicit FenwickTree(int n) : N(n), bit(n + 1, 0) {}

    // a[index] に value を加える。
    void add(int index,ll value){
        assert(0 <= index && index < N);
        for(int i = index + 1;i <= N;i += i & -i){
            bit[i] += value;
        }
    }

    // 半開区間 [0,r) の総和を返す。
    ll sum(int r) const{
        assert(0 <= r && r <= N);
        ll res = 0;
        for(int i = r;i > 0;i -= i & -i){
            res += bit[i];
        }
        return res;
    }

    // 半開区間 [l,r) の総和を返す。
    ll sum(int l,int r) const{
        assert(0 <= l && l <= r && r <= N);
        return sum(r) - sum(l);
    }

    // sum(0,index+1) >= value となる最小の index を返す。
    // 全要素が非負であることが前提。全体の和より value が大きければ N を返す。
    int lower_bound(ll value) const{
        if(value <= 0) return 0;

        int index = 0;
        int step = 1;
        while(step < N) step <<= 1;

        for(;step > 0;step >>= 1){
            int next = index + step;
            if(next <= N && bit[next] < value){
                index = next;
                value -= bit[next];
            }
        }
        return index;
    }
};

using BIT = FenwickTree;

// i < j かつ a[i] > a[j] となる組の数(転倒数)を O(N log N) で返す。
// 座標圧縮するので負数や重複があってもよい。元の配列は変更しない。
template<class T>
ll inversion_count(const vector<T>& a){
    vector<T> xs = a;
    sort(xs.begin(),xs.end());
    xs.erase(unique(xs.begin(),xs.end()),xs.end());

    BIT freq(xs.size());
    ll res = 0;
    for(int i = (int)a.size() - 1;i >= 0;i--){
        int pos = lower_bound(xs.begin(),xs.end(),a[i]) - xs.begin();
        // 右側にある a[i] 未満の要素だけを数える。
        res += freq.sum(pos);
        freq.add(pos,1);
    }
    return res;
}

ll solve(vector<ll> &A,ll x){
    ll N = A.size();
    vector<ll> S(N + 1,0);
    rep(i,N) S[i + 1] += S[i] + A[i] - x;

    return inversion_count(S);
}

int main() {
    ll N,K;
    cin >> N >> K;
    vector<ll> A(N);
    rep(i,N) cin >> A[i];

    ll ok = 0,ng = inf;
    while(ng - ok > 1){
        ll m = (ok + ng) / 2;
        if(solve(A,m) < K) ok = m;
        else ng = m;
    }

    cout << ok << endl;
}