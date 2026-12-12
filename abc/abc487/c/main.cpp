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

const int dy[] = {1,0,-1,0};
const int dx[] = {0,1,0,-1};

// 長方形盤面の4近傍BFS。壁/範囲外の始点なら全マス-1。O(HW)。
vector<vector<int>> grid_bfs(const vector<vector<int>>& G,pair<int,int> start){
    int H = static_cast<int>(G.size());
    int W = 0;
    if(H > 0) W = static_cast<int>(G[0].size());
    for(const auto& row : G) assert(static_cast<int>(row.size()) == W);
    vector<vector<int>> dist(H,vector<int>(W,-1));
    int sy = start.first;
    int sx = start.second;
    if(sy < 0 || sy >= H || sx < 0 || sx >= W) return dist;
    queue<pair<int,int>> Q;
    dist[sy][sx] = 1;
    Q.push({sy,sx});
    while(!Q.empty()){
        int y = Q.front().first;
        int x = Q.front().second;
        int katasa = G[y][x];
        Q.pop();
        for(int k = 0;k < 4;k++){
            int ny = y + dy[k],nx = x + dx[k];
            if(ny < 0 || ny >= H || nx < 0 || nx >= W) continue;
            if(dist[ny][nx] != -1) continue;

            if(dist[y][x] % 2 == 0) if(G[y][x] >= G[ny][nx]) continue;
            if(dist[y][x] % 2 == 1) if(G[y][x] <= G[ny][nx]) continue;

            dist[ny][nx] = dist[y][x] + 1;
            Q.push({ny,nx});
        }
    }
    return dist;
}

int main() {
    int N;
    cin >> N;
    vector<vector<int>> A(N,vector<int>(N));
    rep(i,N){
        rep(j,N){
            cin >> A[i][j];
        }
    }

    auto dist = grid_bfs(A,{0,0});

    /*rep(i,N){
        rep(j,N){
            cout << dist[i][j];
        }
        cout << endl;
    }*/

    cout << dist[N - 1][N - 1] << endl;
}