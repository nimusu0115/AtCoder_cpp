//Library source:
//https://github.com/nimusu0115/AtCoder_cpp

#include<bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;
using mint = modint998244353;
#define ll long long
#define rep(i,n) for(ll i = 0;i < n;i++)
#define rrep(i,n) for(ll i = n - 1;i >= 0;i--)
#define onerep(i,n) for(ll i = 1;i <= n;i++)
#define ALL(a)  (a).begin(),(a).end()
const int inf = 1<<30;
const ll llinf = 1LL<<60;
const double PI = 3.141592653589;
template<class T> void chmax(T& a,T b){ if(a < b) a = b;}
template<class T> void chmin(T& a,T b){ if(a > b) a = b;}
// 無重みグラフの最短辺数。到達不能=-1。O(V+E)、空グラフは空配列。
vector<int> bfs(const vector<vector<pair<int,int>>>& G,int start){
    int N = static_cast<int>(G.size());
    vector<int> dist(N,-1);
    vector<vector<int>> seen(N,vector<int>(2,-1));
    if(N == 0) return dist;
    assert(0 <= start && start < N);
    queue<vector<int>> Q;

    dist[start] = 0;
    Q.push({start,0,-1});
    while(!Q.empty()){
        int pos = Q.front()[0];
        int d = Q.front()[1];
        int preclr = Q.front()[2];
        Q.pop();
        for(auto v : G[pos]){
            int to = v.first;
            int clr = v.second;
            if(preclr == clr) continue;
            if(seen[to][0] != -1 && seen[to][1] != -1) continue;
            if(seen[to][0] == -1){
                if(to != 0) dist[to] = d + 1;
                seen[to][0] = clr;
            }
            else{
                if(seen[to][0] == clr) continue;
                seen[to][1] = clr;
            }
            
            Q.push({to,d + 1,clr});
        }
    }
    return dist;
}

int main() {
    int N,M;
    cin >> N >> M;
    vector<vector<pair<int,int>>> G(N);
    rep(i,M){
        int u,v;
        ll c;
        cin >> u >> v >> c;
        u--,v--;
        G[u].push_back({v,c}); // {行き先, 重み}
    }

    vector<int> dist = bfs(G,0);
    //rep(i,N) cout << dist[i] << endl;
    cout << dist[N - 1] << endl;
}