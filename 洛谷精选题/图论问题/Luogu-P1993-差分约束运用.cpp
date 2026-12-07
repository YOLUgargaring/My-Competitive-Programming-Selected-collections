// #pragma GCC optimize("O3")
//KTN code
#include<bits/stdc++.h>
#define int long long int
#define pii pair<int,int>
#define pque priority_queue 
#define umap unordered_map
#define uset unordered_set
#define fixout(x) fixed<<setprecision(x)
#define all(x) x.begin(),x.end()
#define rep(i,s,e) for(int i=s;i<=e;i++)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecgrid(type,name,row,col,val) vector<vector<type>>name(row,vector<type>(col,val))
#define vecube(type,name,row,col,height,val) vector<vector<vector<type>>>name \
                                            (row,vector<vector<type>>(col,vector<type>(height,val)))
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(int i=0;i<name.size();i++) cout<<name[i]<<" \n"[i==name.size()-1];
#define coutfix(x) fixed<<setprecision(x)
#define fastIO ios::sync_with_stdio(0);cin.tie(nullptr);
using namespace std;

constexpr int MX=INT_MAX;
constexpr int MN=INT_MIN;
constexpr int LMX=LLONG_MAX;
constexpr int LMN=LLONG_MIN;
constexpr double eps=1e-6;
constexpr int BIG=1e18;
constexpr int mod=998244353;
// constexpr int mod=1e9+7;
constexpr bool Tcase=0;
/*-------------------------DEFINE WORK END HERE-------------------------*/

struct SPFA{//SPFA求单源最短路并判断从起点可达的负环
    int n;//图的节点数
    int INF;//表示不可达的无穷大距离
    vector<vector<pii>>tu;//tu[u]存储{终点v,边权w}
    vector<int>dis;//dis[u]:起点s到节点u的当前最短距离
    vector<int>cnt;//cnt[u]:当前最短路s->u经过的边数
    vector<bool>inq;//inq[u]:节点u当前是否在队列中

    SPFA(int n):n(n),INF(LLONG_MAX/4),tu(n+1),dis(n+1),cnt(n+1),inq(n+1,false){}

    void add(int u,int v,int w){//向图中添加一条有向边u->v
        tu[u].push_back({v,w});
    }

    bool checkNegCycle(int s){//判断是否存在从起点s可达的负环
        fill(dis.begin(),dis.end(),INF);//fill将dis容器中的所有元素统一赋值为INF
        fill(cnt.begin(),cnt.end(),0);
        fill(inq.begin(),inq.end(),false);
        queue<int>q;
        dis[s]=0;
        q.push(s);
        inq[s]=true;

        while(!q.empty()){
            int u=q.front();
            q.pop();
            inq[u]=false;
            for(auto &[v,w]:tu[u]){
                if(dis[u]+w<dis[v]){//经过u可以继续缩短s->v的距离
                    dis[v]=dis[u]+w;
                    cnt[v]=cnt[u]+1;
                    //n个节点构成的无环简单路径至多经过n-1条边;
                    //若一条不断变短的路径经过至少n条边,其中必然重复经过某个节点,
                    //重复部分就是一个从s可达的负环
                    if(cnt[v]>=n) return true;
                    if(!inq[v]){
                        q.push(v);
                        inq[v]=true;
                    }
                }
            }
        }
        return false;
    }

    int query(int u){//无负环时查询起点到节点u的最短距离,需先调用checkNegCycle(s)
        return dis[u];
    }

    bool reachable(int u){//无负环时查询节点u是否能从起点到达
        return dis[u]!=INF;
    }
};

void ktn(){
    int n,m;
    cin>>n>>m;
    SPFA G(n+1);
    // x_i-x_j≤c => j -c-> i
    // 情况1: x_a-x_b≥c => x_b-x_a≤-c => a -(-c)-> b
    // 情况2: x_a-x_b≤c => b -c-> a
    // 情况3: x_a=x_b => x_a-x_b≤0且x_a-x_b≥0 => a -0-> b,b -0-> a
    while(m--){
        int op,a,b,c;
        cin>>op>>a>>b;
        if(op==1){
            cin>>c;
            G.add(a,b,-c);
        }
        else if(op==2){
            cin>>c;
            G.add(b,a,c);
        }
        else if(op==3){
            G.add(a,b,0);
            G.add(b,a,0);
        }
    }
    rep(i,1,n) G.add(n+1,i,0);
    G.checkNegCycle(n+1)?cout<<"No":cout<<"Yes";
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}