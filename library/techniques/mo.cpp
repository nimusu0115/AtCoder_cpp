#include<bits/stdc++.h>
using namespace std;

// Mo's Algorithm。更新のない配列の区間クエリをまとめて処理する。
// 追加・削除・答えの取得が O(1) なら O(N√Q + Q log(Q+1))、補助空間 O(Q)。
struct Mo{
    struct Query{
        int l,r,id;
    };
    int N;
    vector<Query> queries;

    explicit Mo(int N) : N(N){}

    // 0-indexed の半開区間 [l,r) を登録する。空区間も可。
    void add(int l,int r){
        assert(0 <= l && l <= r && r <= N);
        int id = queries.size();
        queries.push_back({l,r,id});
    }

    // 左端のブロック順に処理し、右端の移動方向をブロックごとに反転する。
    struct Compare{
        int width;
        bool operator()(const Query& a,const Query& b) const{
            int x = a.l / width;
            int y = b.l / width;
            if(x != y) return x < y;
            if(x % 2 == 0) return a.r < b.r;
            return a.r > b.r;
        }
    };

    vector<Query> ordered_queries() const{
        int Q = queries.size();
        if(Q == 0) return {};
        int width = max(1,(int)(N / sqrt(Q)));
        vector<Query> order = queries;
        sort(order.begin(),order.end(),Compare{width});
        return order;
    }

    // 空区間の状態を渡す。add(i), erase(i) は値ではなく添字 i を受け取る。
    // answer() の結果をクエリの登録順に返す。
    template<class State>
    auto run(State state) const{
        vector<decltype(state.answer())> ans(queries.size());
        int l = 0,r = 0;
        for(auto q : ordered_queries()){
            // 先に広げれば、離れた区間へ移るときも未追加の要素を削除しない。
            while(l > q.l) state.add(--l);
            while(r < q.r) state.add(r++);
            while(l < q.l) state.erase(l++);
            while(r > q.r) state.erase(--r);
            ans[q.id] = state.answer();
        }
        return ans;
    }
};

// 使用例：区間内で A[i] == A[j] となる組 (i < j) の個数を求める。
// 1 <= A[i] <= N とする。値が大きい場合の座標圧縮は examples/mo_distinct.cpp を参照。
// 下のブロックを Mo の後に貼る。問題に合わせて State を書き換える。
/*
struct State{
    const vector<int>& A;
    vector<int> cnt;
    long long pairs = 0;

    State(const vector<int>& A) : A(A),cnt(A.size() + 1,0){}

    void add(int i){
        int x = A[i];
        pairs += cnt[x]; // すでにある x と1組ずつ作れる
        cnt[x]++;
    }
    void erase(int i){
        int x = A[i];
        cnt[x]--;
        pairs -= cnt[x]; // 残った x の個数だけ組が減る
    }
    long long answer() const{
        return pairs;
    }
};

int main(){
    int N,Q;
    cin >> N >> Q;
    vector<int> A(N);
    for(int i = 0;i < N;i++) cin >> A[i];

    Mo mo(N);
    for(int i = 0;i < Q;i++){
        int l,r;
        cin >> l >> r;
        mo.add(l - 1,r); // 1始まりの閉区間 [l,r] を0始まりの半開区間に変換
    }

    auto ans = mo.run(State(A));
    for(int i = 0;i < Q;i++) cout << ans[i] << '\n';
}
*/

// 入力例
// 5 3
// 1 2 1 1 2
// 1 5
// 2 4
// 3 3
//
// 出力例
// 4
// 1
// 0
// 最初の区間では 1 が3個で3組、2 が2個で1組。
