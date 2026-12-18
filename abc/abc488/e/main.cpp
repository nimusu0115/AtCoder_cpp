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

// 値の大小関係を保ったまま、0～種類数-1の連続した整数へ変換する座標圧縮。
template<class T>
struct BITCoordinateCompression{
    vector<T> values;

    // dataに含まれる値をソートし、重複を取り除いて前計算する。
    explicit BITCoordinateCompression(const vector<T>& data) : values(data){
        sort(values.begin(),values.end());
        values.erase(unique(values.begin(),values.end()),values.end());
    }

    // valueを圧縮した後の番号を返す。前提: valueはdataに含まれている。
    int get(const T& value) const{
        return static_cast<int>(lower_bound(values.begin(),values.end(),value) - values.begin());
    }

    // data全体を圧縮後の番号へ変換して返す。
    vector<int> compress(const vector<T>& data) const{
        vector<int> res;
        res.reserve(data.size());
        for(const T& value : data) res.push_back(get(value));
        return res;
    }

    // 圧縮後の番号 index に対応する元の値を返す。
    const T& value(int index) const{
        return values[index];
    }

    // 異なる値の種類数を返す。
    int size() const{
        return static_cast<int>(values.size());
    }
};

// i < j かつ a[i] > a[j] となる組の数(転倒数)を O(N log N) で返す。
// 座標圧縮するので負数や重複があってもよい。元の配列は変更しない。
template<class T>
ll inversion_count(const vector<T>& A){
    int N = A.size();
    BITCoordinateCompression<T> cc(A);
    vector<int> B = cc.compress(A);

    BIT bit(cc.size());
    ll ans = 0;
    rrep(i,N){
        // 右側にある A[i] 未満の要素だけを数える。
        ans += bit.sum(B[i]);
        bit.add(B[i],1);
    }
    return ans;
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