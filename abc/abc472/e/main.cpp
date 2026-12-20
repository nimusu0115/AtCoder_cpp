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

// 連結無向木の親・深さ・部分木サイズ・DFS前順。構築O(N)、空木も可。
// 根の親=-1。orderの逆順が子から親への木DP順になる。再帰なし。
struct TreeInfo{
    vector<int> parent;
    vector<int> depth;
    vector<int> subtree_size;
    vector<int> order;
    explicit TreeInfo(const vector<vector<int>>& tree,int root = 0){
        int N = static_cast<int>(tree.size());
        parent.assign(N,-1);
        depth.assign(N,-1);
        subtree_size.assign(N,1);
        if(N == 0) return;
        assert(0 <= root && root < N);
        vector<int> stack = {root};
        depth[root] = 0;
        while(!stack.empty()){
            int v = stack.back();
            stack.pop_back();
            order.push_back(v);
            for(int i = static_cast<int>(tree[v].size()) - 1;i >= 0;i--){
                int to = tree[v][i];
                if(depth[to] != -1) continue;
                parent[to] = v;
                depth[to] = depth[v] + 1;
                stack.push_back(to);
            }
        }
        assert(static_cast<int>(order.size()) == N);
        for(int i = N - 1;i > 0;i--){
            int v = order[i];
            subtree_size[parent[v]] += subtree_size[v];
        }
    }

    // u から v までの頂点列を両端を含めて返す。頂点数を K として O(K)。
    vector<int> path_vertices(int u,int v) const{
        vector<int> path,tail;
        // 深い側から親をたどり、合流した頂点は一度だけ加える。
        while(u != v){
            if(depth[u] >= depth[v]){
                path.push_back(u);
                u = parent[u];
            }
            else{
                tail.push_back(v);
                v = parent[v];
            }
        }
        path.push_back(u);
        path.insert(path.end(),tail.rbegin(),tail.rend());
        return path;
    }
};


int main() {
    int T;
    cin >> T;

    while(T > 0){
        T--;

        int N,M;
        cin >> N >> M;
        vector<int> U(M),V(M);
        vector<vector<int>> G(N);
        rep(i,M){
            int u,v;
            cin >> u >> v;
            u--,v--;
            U[i] = u;
            V[i] = v;
            G[u].push_back(v);
            G[v].push_back(u); // 有向グラフならこの行を消す
        }

        auto tree = spanning_tree(G).tree;
        auto depth = spanning_tree(G).depth;
        TreeInfo t = TreeInfo(tree);
        
        bool flg = false;
        rep(i,M){
            if((depth[U[i]] - depth[V[i]]) % 2 != 0) continue;
            auto path = t.path_vertices(U[i],V[i]);
            cout << path.size() << endl;
            rep(i,path.size()){
                cout << path[i] + 1;
                if(i != path.size() - 1) cout << " ";
            }
            cout << endl;
            flg = true;
            break;
        }
        if(!flg) cout << -1 << endl;
    }
}