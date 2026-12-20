#include<bits/stdc++.h>
#include<atcoder/fenwicktree>
using namespace std;

// 更新のない配列の区間クエリを先読みし、右端の小さい順に処理する。
// 各関数は登録順に答えを返す。空区間の答えは0。補助空間 O(N+Q)。
struct OfflineBIT{
    struct Query{
        int l,id;
    };
    int N,Q = 0;
    vector<vector<Query>> by_right;

    explicit OfflineBIT(int N) : N(N),by_right(N + 1){}

    // 0始まりの半開区間 [l,r) を登録する。
    void add(int l,int r){
        assert(0 <= l && l <= r && r <= N);
        by_right[r].push_back({l,Q});
        Q++;
    }

    // 区間内の異なる値の個数。O((N+Q) log(N+1))。
    template<class T>
    vector<int> distinct(const vector<T>& A) const{
        assert((int)A.size() == N);
        atcoder::fenwick_tree<int> bit(N);
        map<T,int> last;
        vector<int> ans(Q);
        for(int r = 1;r <= N;r++){
            // [0,r) で各値の最後の出現位置にだけ1を置く。
            T x = A[r - 1];
            if(last.count(x)) bit.add(last[x],-1);
            bit.add(r - 1,1);
            last[x] = r - 1;

            for(auto q : by_right[r]){
                ans[q.id] = bit.sum(q.l,r);
            }
        }
        return ans;
    }

    // 区間内で A[i] == A[j] となる組 i < j の個数。
    // 出現回数で平方分割する。B = floor(√N)、H = B 回を超えて現れる値の種類数。
    // O((NB+Q) log(N+1) + H(N+Q))。H <= N/(B+1)。
    template<class T>
    vector<long long> equal_pairs(const vector<T>& A) const{
        assert((int)A.size() == N);
        vector<long long> ans(Q);
        int B = sqrt(N);
        map<T,vector<int>> pos;
        for(int i = 0;i < N;i++) pos[A[i]].push_back(i);

        vector<int> prev(N,-1);
        for(const auto& entry : pos){
            const auto& P = entry.second;
            if((int)P.size() <= B){
                // 少ない値は同じ値の直前の位置を記録し、後でペアを列挙する。
                for(int i = 1;i < (int)P.size();i++) prev[P[i]] = P[i - 1];
                continue;
            }
            // 多い値は累積和で区間内の出現数 k を求め、kC2 を加える。
            vector<int> S(N + 1);
            for(int i : P) S[i + 1] = 1;
            for(int r = 1;r <= N;r++){
                S[r] += S[r - 1];
                for(auto q : by_right[r]){
                    long long k = S[r] - S[q.l];
                    ans[q.id] += k * (k - 1) / 2;
                }
            }
        }

        // 右側が r-1 のペアを追加する。BITにはペアの左側の位置を記録する。
        atcoder::fenwick_tree<long long> bit(N);
        for(int r = 1;r <= N;r++){
            for(int i = prev[r - 1];i != -1;i = prev[i]) bit.add(i,1);
            for(auto q : by_right[r]){
                ans[q.id] += bit.sum(q.l,r);
            }
        }
        return ans;
    }
};

// main() 用の使用例。1始まりの閉区間 [l,r] で種類数を求める。
/*
    int N,Q;
    cin >> N >> Q;
    vector<long long> A(N);
    for(int i = 0;i < N;i++) cin >> A[i];

    OfflineBIT bit(N);
    for(int i = 0;i < Q;i++){
        int l,r;
        cin >> l >> r;
        bit.add(l - 1,r);
    }
    auto ans = bit.distinct(A); // 同じ値のペア数なら bit.equal_pairs(A)
    for(int i = 0;i < Q;i++) cout << ans[i] << '\n';
*/
// 入力例
// 5 3
// 1 2 1 1 2
// 1 5
// 2 4
// 3 3
// 出力は種類数なら 2, 2, 1、ペア数なら 4, 1, 0（各行に1個）。
