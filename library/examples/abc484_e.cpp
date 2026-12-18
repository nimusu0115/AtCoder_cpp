//Library source:
//https://github.com/nimusu0115/AtCoder_cpp

#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define rep(i,n) for(ll i = 0;i < n;i++)
#define ALL(a)  (a).begin(),(a).end()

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

// i < j かつ L <= A[j] - A[i] <= R となる組の数。O(N log N)。
// A は64bit以下の符号付き整数列。差と検索範囲は128bitで扱う。
template<class T>
ll generalized_inversion_count(const vector<T> &A,__int128 L,__int128 R){
    static_assert(is_integral_v<T> && is_signed_v<T> && sizeof(T) <= 8);
    const __int128 limit = (__int128)LLONG_MAX - LLONG_MIN;
    L = max(L,-limit);
    R = min(R,limit);
    if(L > R) return 0;

    int N = A.size();
    vector<T> B = A;
    sort(ALL(B));
    B.erase(unique(ALL(B)),B.end());

    BIT bit(B.size());
    ll ans = 0;
    rep(i,N){
        // A[i] - R 以上 A[i] - L 以下の値を数える
        int l = lower_bound(ALL(B),A[i] - R) - B.begin();
        int r = upper_bound(ALL(B),A[i] - L) - B.begin();
        ans += bit.sum(l,r);

        int p = lower_bound(ALL(B),A[i]) - B.begin();
        bit.add(p,1);
    }
    return ans;
}

// ABC484 E - Subsegment Sum Finder
// https://atcoder.jp/contests/abc484/tasks/abc484_e
int main() {
    ll N,L,R;
    if(!(cin >> N >> L >> R)) return 0;
    vector<ll> A(N);
    rep(i,N) cin >> A[i];

    vector<ll> S(N + 1,0);
    rep(i,N) S[i + 1] = S[i] + A[i];

    // [i,j) の和は S[j] - S[i]
    ll ans = generalized_inversion_count(S,L,R);
    cout << ans << endl;
}
