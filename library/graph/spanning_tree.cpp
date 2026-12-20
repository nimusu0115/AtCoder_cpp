#include<bits/stdc++.h>
using namespace std;

struct SpanningTreeResult{
    vector<vector<int>> tree; // 極大木（非連結なら全域森）の隣接リスト
    vector<int> parent,depth; // 根の親は -1、深さは 0
    vector<int> roots; // 各連結成分の根
};

// 無向グラフを BFS し、初めて頂点に到達した辺だけを採用する。O(N+M)。
// root から頂点番号順に一周し、未訪問の頂点を次の木の根にする。
SpanningTreeResult spanning_tree(const vector<vector<int>>& G,int root = 0){
    int N = G.size();
    SpanningTreeResult res;
    res.tree.resize(N);
    res.parent.assign(N,-1);
    res.depth.assign(N,-1);
    if(N == 0) return res;
    assert(0 <= root && root < N);

    queue<int> Q;
    for(int i = 0;i < N;i++){
        int start = (root + i) % N;
        if(res.depth[start] != -1) continue;
        res.roots.push_back(start);
        res.depth[start] = 0;
        Q.push(start);
        while(!Q.empty()){
            int v = Q.front();
            Q.pop();
            for(int to : G[v]){
                if(res.depth[to] != -1) continue;
                res.tree[v].push_back(to);
                res.tree[to].push_back(v);
                res.parent[to] = v;
                res.depth[to] = res.depth[v] + 1;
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
    auto res = spanning_tree(G,0);
    // 採用した辺を1本ずつ出力する。
    rep(v,N){
        if(res.parent[v] == -1) continue;
        cout << res.parent[v] + 1 << " " << v + 1 << endl;
    }
*/
