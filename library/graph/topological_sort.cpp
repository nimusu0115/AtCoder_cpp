#include<bits/stdc++.h>
using namespace std;

// 入力例は main() 内に貼る。rep は普段のテンプレートのものを使う。
// #define rep(i,n) for(long long i = 0;i < n;i++)

// 閉路があれば空配列。空グラフも空配列。既定は辞書順最小、O(E+V log V)。
// lexicographical=falseならqueueを使いO(V+E)。入力は有向グラフ。
vector<int> topological_sort(const vector<vector<int>>& G,bool lexicographical = true){
    int N = static_cast<int>(G.size());
    vector<int> indegree(N),order;
    for(int from = 0;from < N;from++){
        for(int to : G[from]) indegree[to]++;
    }
    priority_queue<int,vector<int>,greater<int>> Q;
    queue<int> normal_Q;
    for(int pos = 0;pos < N;pos++){
        if(indegree[pos] != 0) continue;
        if(lexicographical) Q.push(pos);
        else normal_Q.push(pos);
    }
    while(!Q.empty() || !normal_Q.empty()){
        int pos;
        if(lexicographical){
            pos = Q.top();
            Q.pop();
        }
        else{
            pos = normal_Q.front();
            normal_Q.pop();
        }
        order.push_back(pos);
        for(int to : G[pos]){
            indegree[to]--;
            if(indegree[to] != 0) continue;
            if(lexicographical) Q.push(to);
            else normal_Q.push(to);
        }
    }
    if(static_cast<int>(order.size()) != N) return {};
    return order;
}

// トポロジカルソート・有向グラフ（N M、続いて M 本の辺。頂点番号は1始まり）
/*
    int N,M;
    cin >> N >> M;
    vector<vector<int>> G(N);
    rep(i,M){
        int u,v;
        cin >> u >> v;
        u--,v--;
        G[u].push_back(v);
    }
    auto order = topological_sort(G); // N > 0 で order.empty() なら閉路あり
*/
