// ABC489 E の区間の両端を点 (A,B) として平面走査する例。
// 提出時は PlaneSweep とその include を main の前に貼る。
#include "../geometry/plane_sweep.cpp"

int main(){
    int N;
    ll M;
    if(!(cin >> N >> M)) return 0;
    const ll inf = 1LL << 60;
    PlaneSweep sweep;
    for(int i = 0;i < N;i++){
        ll S,L;
        cin >> S >> L;
        ll a = S - 1;
        ll b = a + L - 1;
        sweep.add(a,b);
        // A <= b+1 かつ B >= a+M-1。整数なので A < b+2 と書ける。
        sweep.query(-inf,b + 2,a + M - 1,inf);
    }
    ll ans = 0;
    for(ll x : sweep.run()) ans += x;
    cout << ans << endl;
}
