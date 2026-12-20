#include<bits/stdc++.h>
using namespace std;
using ll = long long;

// 各左端 l に対して、空でない半開区間 [l,r) の右端を R[l] に格納する。
// 条件を満たす区間がなければ R[l] = l。区間の長さは R[l] - l。

// 非負の配列で、区間和が K 以下となる最大の r。O(N)。
vector<int> right_sum_at_most(const vector<ll>& A,ll K){
    int N = A.size();
    vector<int> R(N);
    int r = 0;
    ll sum = 0;
    for(int l = 0;l < N;l++){
        while(r < N && A[r] <= K - sum){
            sum += A[r];
            r++;
        }
        R[l] = r;

        if(l == r) r++;
        else sum -= A[l];
    }
    return R;
}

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

// 異なる値が K 種類以下となる最大の r。文字列にも使える。O(N log N)。
template<class T>
vector<int> right_distinct_at_most(const T& A,int K){
    int N = A.size();
    vector<int> R(N);
    map<typename T::value_type,int> cnt;
    int r = 0;
    for(int l = 0;l < N;l++){
        while(r < N && ((int)cnt.size() < K || cnt.count(A[r]))){
            cnt[A[r]]++;
            r++;
        }
        R[l] = r;

        if(l == r) r++;
        else if(--cnt[A[l]] == 0) cnt.erase(A[l]);
    }
    return R;
}

// 使用例1：区間和が K 以下となる区間の総数。
ll count_subarrays_sum_at_most(const vector<ll>& A,ll K){
    auto R = right_sum_at_most(A,K);
    ll ans = 0;
    for(int l = 0;l < (int)R.size();l++) ans += R[l] - l;
    return ans;
}

// 使用例2：区間和が K 以上となる最短の長さ。存在しなければ -1。
int min_subarray_length_sum_at_least(const vector<ll>& A,ll K){
    auto R = right_sum_at_least(A,K);
    int N = A.size();
    int ans = N + 1;
    for(int l = 0;l < N;l++){
        if(R[l] > l) ans = min(ans,R[l] - l);
    }
    if(ans == N + 1) return -1;
    return ans;
}

// 使用例3：異なる値が K 種類以下となる最長の長さ。
template<class T>
int longest_subarray_at_most_k_distinct(const vector<T>& A,int K){
    auto R = right_distinct_at_most(A,K);
    int ans = 0;
    for(int l = 0;l < (int)R.size();l++) ans = max(ans,R[l] - l);
    return ans;
}
