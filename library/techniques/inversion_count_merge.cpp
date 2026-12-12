#include<bits/stdc++.h>
using namespace std;
using ll = long long;

// [l,r) の転倒数を数え、この区間を昇順に並べる。
template<class T>
ll inversion_count_merge_impl(vector<T>& a,vector<T>& tmp,int l,int r){
    if(r - l <= 1) return 0;

    int m = l + (r - l) / 2;
    ll res = inversion_count_merge_impl(a,tmp,l,m);
    res += inversion_count_merge_impl(a,tmp,m,r);

    int i = l;
    int j = m;
    for(int k = l;k < r;k++){
        if(i == m || (j < r && a[j] < a[i])){
            // 右の値は左に残る m - i 個のすべてより小さい。
            res += m - i;
            tmp[k] = a[j++];
        }else{
            // 等しいときは左を先に取り、転倒に含めない。
            tmp[k] = a[i++];
        }
    }
    copy(tmp.begin() + l,tmp.begin() + r,a.begin() + l);
    return res;
}

// i < j かつ a[i] > a[j] となる組の数を返す。元の配列は変更しない。
// 時間 O(N log N)、追加領域 O(N)。座標圧縮は不要。
template<class T>
ll inversion_count_merge(vector<T> a){
    vector<T> tmp = a;
    return inversion_count_merge_impl(a,tmp,0,(int)a.size());
}
