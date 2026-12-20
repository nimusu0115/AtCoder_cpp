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

// n が大きいときの nCk。n は mod 以上でもよい。mod は素数。
template<class Mint>
struct LargeCombination{
    vector<Mint> finv; // finv[i] = 1 / i!

    // 0 <= max_k < mod。前計算 O(max_k + log mod)、メモリ O(max_k)。
    explicit LargeCombination(int max_k){
        assert(0 <= max_k && max_k < Mint::mod());
        finv.resize(max_k + 1);
        Mint fact = 1;
        for(int i = 1;i <= max_k;i++) fact *= i;

        finv[max_k] = fact.inv();
        for(int i = max_k;i > 0;i--){
            finv[i - 1] = finv[i] * i;
        }
    }

    // nCk = n * (n-1) * ... * (n-k+1) / k!
    // nCk = nC(n-k) を利用し、1回 O(min(k,n-k))。
    Mint com(long long n,long long k) const{
        if(n < 0 || k < 0 || k > n) return 0;
        k = min(k,n - k);
        assert(k < (int)finv.size());
        Mint ans = 1;
        for(int i = 0;i < k;i++) ans *= n - i;
        return ans * finv[k];
    }
};

int main() {
    LargeCombination<mint> comb(1000000);

    int N;
    cin >> N;
    vector<ll> P(N,0),C(N),D(N),ame(N,0);
    onerep(i,N - 1) cin >> P[i],P[i]--;
    rep(i,N) cin >> C[i];
    rep(i,N) cin >> D[i];

    vector<vector<int>> G(N,vector<int>{});
    onerep(i,N - 1){
        G[i].push_back(P[i]);
        G[P[i]].push_back(i);
    }

    auto T = TreeInfo(G,0);
    auto order = T.order;
    reverse(ALL(order));

    rep(i,N){
        ame[order[i]] += C[order[i]];
        if(i != N - 1) ame[P[order[i]]] += ame[order[i]] - D[order[i]];
    }

    mint ans = 1;

    rep(i,N){
        if(ame[i] < D[i]) ans = 0;
        ans *= comb.com(ame[i],D[i]);
    }

    cout << ans.val() << endl;
}