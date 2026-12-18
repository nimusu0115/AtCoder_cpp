#include<bits/stdc++.h>
using namespace std;
using ll = long long;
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

// i < j かつ L <= a[j] - a[i] <= R となる組の数。両端を含む。
// T は64bit以下の符号付き整数。時間 O(N log N)、追加領域 O(N)。
// 端点の計算には __int128 を使う。入力は変更しない。
template<class T>
ll generalized_inversion_count(const vector<T>& a,__int128 L,__int128 R){
    static_assert(is_integral_v<T> && is_signed_v<T> && sizeof(T) <= 8);
    // 64bit整数同士の差の範囲に絞り、端点の減算も安全にする。
    const __int128 limit = (__int128)LLONG_MAX - LLONG_MIN;
    L = max(L,-limit);
    R = min(R,limit);
    if(L > R) return 0;

    vector<T> xs = a;
    sort(xs.begin(),xs.end());
    xs.erase(unique(xs.begin(),xs.end()),xs.end());

    BIT freq(xs.size());
    ll res = 0;
    for(T v : a){
        // v = a[j]。登録済みの a[i] のうち v-R <= a[i] <= v-L を数える。
        int l = lower_bound(xs.begin(),xs.end(),v - R) - xs.begin();
        int r = upper_bound(xs.begin(),xs.end(),v - L) - xs.begin();
        res += freq.sum(l,r);

        // 自分自身を数えないように、検索後に登録する。
        int pos = lower_bound(xs.begin(),xs.end(),v) - xs.begin();
        freq.add(pos,1);
    }
    return res;
}
