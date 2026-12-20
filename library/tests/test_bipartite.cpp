#include "../graph/bipartite.cpp"

bool brute(const vector<vector<int>>& G){
    int N = G.size();
    for(int mask = 0;mask < (1 << N);mask++){
        bool ok = true;
        for(int v = 0;v < N;v++){
            for(int to : G[v]){
                if(((mask >> v) & 1) == ((mask >> to) & 1)) ok = false;
            }
        }
        if(ok) return true;
    }
    return false;
}

int main(){
    assert(bipartite({}).ok);
    assert(!bipartite({{0}}).ok);
    assert(!bipartite({{},{2,3},{1,3},{1,2}}).ok);
    auto res = bipartite({{2,2,3},{},{0,0},{0},{5},{4}});
    assert(res.ok);
    assert((res.color == vector<int>{0,0,1,1,0,1}));
    assert((res.component == vector<int>{0,1,0,0,2,2}));
    assert((res.cnt == vector<array<int,2>>{{1,2},{1,0},{1,1}}));

    mt19937 rng(472);
    for(int trial = 0;trial < 1000;trial++){
        int N = 1 + rng() % 9;
        vector<vector<int>> G(N);
        for(int i = 0;i < N;i++){
            for(int j = i + 1;j < N;j++){
                if(rng() % 3 != 0) continue;
                G[i].push_back(j);
                G[j].push_back(i);
            }
        }
        auto r = bipartite(G);
        assert(r.ok == brute(G));
        if(!r.ok){
            assert(r.color.empty() && r.component.empty() && r.cnt.empty());
            continue;
        }
        vector<array<int,2>> cnt(r.cnt.size());
        for(int v = 0;v < N;v++){
            assert(r.color[v] == 0 || r.color[v] == 1);
            cnt.at(r.component[v])[r.color[v]]++;
            for(int to : G[v]){
                assert(r.component[v] == r.component[to]);
                assert(r.color[v] != r.color[to]);
            }
        }
        assert(cnt == r.cnt);
    }
    int N = 200000;
    vector<vector<int>> G(N);
    for(int i = 1;i < N;i++){
        G[i - 1].push_back(i);
        G[i].push_back(i - 1);
    }
    auto path = bipartite(G);
    assert(path.ok && path.cnt.size() == 1);
    assert(path.cnt[0][0] == N / 2 && path.cnt[0][1] == N / 2);
}
