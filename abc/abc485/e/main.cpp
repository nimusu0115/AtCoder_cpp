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

vector<int> multi_source_bfs(const vector<vector<int>>& G,const vector<int>& starts){
    int N = static_cast<int>(G.size());
    vector<int> dist(N,-1);
    if(N == 0) return dist;
    queue<int> Q;
    for(int start : starts){
        assert(0 <= start && start < N);
        if(dist[start] != -1) continue;
        dist[start] = 0;
        Q.push(start);
    }
    while(!Q.empty()){
        int pos = Q.front();
        Q.pop();
        for(int to : G[pos]){
            if(dist[to] != -1) continue;
            dist[to] = dist[pos] + 1;
            Q.push(to);
        }
    }
    return dist;
}

int main() {
    int N,M;
    cin >> N >> M;
    vector<int> U(M),V(M),C(M);
    vector<unordered_set<int>> in(N);
    rep(i,N) in[i].insert(0);
    rep(i,M){
        cin >> U[i] >> V[i] >> C[i];
        U[i]--,V[i]--;
        in[V[i]].insert(C[i]);
    }
    
    unordered_map<pair<int,int>,int> m;
    int p = 0;
    rep(i,N){
        for(auto v : in[i]){
            m[{v,i}] = p;
            p++;
        }
    }

    vector<vector<int>> G(p);
    rep(i,M){
        for(auto v : in[U[i]]){
            if(v != C[i]) G[m[{v,U[i]}]].push_back(m[{C[i],V[i]}]);
        }
    }

    int a = in[0].size();
    vector<int> starts(a);
    rep(i,a) starts[i] = i;

    vector<int> dist = multi_source_bfs(G,starts);

    int ans = inf;
    int b = in[N - 1].size();
    rep(i,b){
        if(dist[p - i - 1] == -1) continue;
        chmin(ans,dist[p - i - 1]);
        //cout << minv[p - i - 1].first << " " << minv[p - i - 1].second << " " << dist[p - i - 1] << endl;
    }
    //cout << dist[m[{0,1}]] << endl;
    if(ans == inf) cout << -1 << endl;
    else cout << ans << endl;
    //cout << p << a << b;
}