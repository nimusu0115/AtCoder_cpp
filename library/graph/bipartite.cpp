#include<bits/stdc++.h>
using namespace std;

struct BipartiteResult{
    bool ok = true;
    vector<int> color; // color[v] は頂点 v の色（0 または 1）
    vector<int> component; // component[v] は頂点 v の連結成分番号
    vector<array<int,2>> cnt; // cnt[k][c] は連結成分 k で色 c の頂点数
};

// 無向グラフの二部グラフ判定。非連結でも可。O(N+M)。
// 各連結成分で最小番号の頂点を色0にする。判定失敗時は各配列が空。
BipartiteResult bipartite(const vector<vector<int>>& G){
    int N = G.size();
    BipartiteResult res;
    res.color.assign(N,-1);
    res.component.resize(N);
    queue<int> Q;
    for(int start = 0;start < N;start++){
        if(res.color[start] != -1) continue;
        int k = res.cnt.size();
        res.cnt.push_back({0,0});
        res.color[start] = 0;
        Q.push(start);
        while(!Q.empty()){
            int v = Q.front();
            Q.pop();
            res.component[v] = k;
            res.cnt[k][res.color[v]]++;
            for(int to : G[v]){
                if(res.color[to] == res.color[v]) return {false,{},{},{}};
                if(res.color[to] != -1) continue;
                res.color[to] = 1 - res.color[v];
                Q.push(to);
            }
        }
    }
    return res;
}

// main() 用の入力例。無向グラフで頂点番号は1始まり。
// #define rep(i,n) for(long long i = 0;i < n;i++)
/*
    int N,M;
    cin >> N >> M;
    vector<vector<int>> G(N);
    rep(i,M){
        int u,v;
        cin >> u >> v;
        u--,v--;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    auto res = bipartite(G);
    if(res.ok) cout << "Yes" << endl;
    else cout << "No" << endl;
*/
