#include "../graph/spanning_tree.cpp"
#include "../graph/bfs.cpp"
#include "../graph/bipartite.cpp"

int main(){
    assert(spanning_tree({}).roots.empty());
    auto forest = spanning_tree({{0,1,1},{0,0},{},{4},{3}},3);
    assert((forest.roots == vector<int>{3,0,2}));
    assert((forest.parent == vector<int>{-1,0,-1,-1,3}));

    mt19937 rng(472);
    for(int trial = 0;trial < 500;trial++){
        int N = 1 + rng() % 30;
        int M = rng() % (3 * N);
        vector<vector<int>> G(N);
        for(int i = 0;i < M;i++){
            int u = rng() % N,v = rng() % N;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        int root = rng() % N;
        auto res = spanning_tree(G,root);
        assert(res.roots.front() == root);
        vector<int> depth(N,-1);
        for(int s : res.roots){
            auto dist = bfs(G,s);
            for(int v = 0;v < N;v++){
                if(dist[v] == -1) continue;
                assert(depth[v] == -1);
                depth[v] = dist[v];
            }
        }
        assert(depth == res.depth);
        bool ok = true;
        int degree_sum = 0;
        for(int v = 0;v < N;v++){
            degree_sum += res.tree[v].size();
            int p = res.parent[v];
            assert((p == -1) == (depth[v] == 0));
            if(p != -1){
                assert(depth[p] + 1 == depth[v]);
                assert(count(G[v].begin(),G[v].end(),p) >= 1);
                assert(count(res.tree[v].begin(),res.tree[v].end(),p) == 1);
                assert(count(res.tree[p].begin(),res.tree[p].end(),v) == 1);
            }
            for(int to : G[v]){
                if(depth[v] % 2 == depth[to] % 2) ok = false;
            }
        }
        assert(degree_sum == 2 * (N - (int)res.roots.size()));
        assert(ok == bipartite(G).ok);
    }
}
