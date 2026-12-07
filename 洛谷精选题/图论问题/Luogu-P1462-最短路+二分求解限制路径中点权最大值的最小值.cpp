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

struct Dijkstra{//Dijkstra求非负权有向图的单源最短路
    int n;//图的节点数
    int INF;//表示不可达的无穷大距离
    vector<vector<pii>>tu;//tu[u]存储{终点v,边权w}
    vector<int>dis;//dis[u]:起点s到节点u的最短距离
    vector<int>pre;//pre[u]:最短路中节点u的前一个节点,用于恢复路径
    vector<int>cnt;//cnt[u]:起点s到节点u的最短路数量
    int mod=-1;

    Dijkstra(int n):n(n),INF(LLONG_MAX/4),tu(n+1),dis(n+1),pre(n+1),cnt(n+1){}

    void add(int u,int v,int w){//向图中添加一条非负权有向边u->v
        tu[u].push_back({v,w});
    }

    void build(int s){//以s为起点求到所有节点的最短路;调用查询接口前必须先调用本函数
        fill(dis.begin(),dis.end(),INF);//fill将dis容器中的所有元素统一赋值为INF
        fill(pre.begin(),pre.end(),-1);
        dis[s]=0;
        //priority_queue默认是大根堆;greater<pii>使其变为小根堆,pii按first优先比较,所以存储{距离,节点}
        priority_queue<pii,vector<pii>,greater<pii>>pq;
        pq.push({0,s});
        cnt[s]=1;
        while(!pq.empty()){
            auto [d,u]=pq.top();
            pq.pop();
            if(d!=dis[u]) continue;//同一节点可能多次进入堆;若d不是当前最短距离,说明这是过期状态,直接跳过
            for(auto &[v,w]:tu[u]){
                if(dis[u]+w<dis[v]){//经过u可以得到更短的s->v路径
                    dis[v]=dis[u]+w;
                    pre[v]=u;
                    cnt[v]=(mod!=-1)?cnt[u]%mod:cnt[u];
                    pq.push({dis[v],v});
                }
                else if(dis[u]+w==dis[v]){
                    cnt[v]+=cnt[u];
                    if(mod!=-1) cnt[v]%=mod;
                }
            }
        }
    }

    int query(int u){//查询起点到节点u的最短距离,需先调用build(s)
        return dis[u];
    }

    int queryPaths(int u){//查询起点到节点u的最短路径数量,需先调用build(s)
        int res=(mod!=-1)?cnt[u]%mod:cnt[u];
        return res;
    }

    bool reachable(int u){//查询节点u是否能从起点到达,需先调用build(s)
        return dis[u]!=INF;
    }

    vector<int>getPath(int t){//恢复起点到终点t的一条最短路径,需先调用build(s)
        vector<int>path;
        if(!reachable(t)) return path;//不可达时返回空路径
        int cur=t;
        while(cur!=-1){
            path.push_back(cur);
            cur=pre[cur];//从终点沿pre不断返回起点
        }
        ranges::reverse(path);//当前顺序为终点到起点,翻转后得到起点到终点
        return path;
    }
};

void ktn(){
    int n,m,b;
    cin>>n>>m>>b;
    // 最大值最小化 -> 二分
    vector<int>f(n+1);
    vector<vector<pii>>tu(n+1);
    vector<int>dis(n+1);
    int l=-1,r=0;
    rep(i,1,n){
        cin>>f[i];
        r=max(r,f[i]);
    }
    l=max(f[1],f[n]);
    while(m--){
        int u,v,w;
        cin>>u>>v>>w;
        tu[u].emplace_back(v,w);
        tu[v].emplace_back(u,w);
    }
    auto chk=[&](int mid)->bool {
        fill(all(dis),LMX/2);
        dis[1]=0;
        priority_queue<pii,vector<pii>,greater<pii>>pq;
        pq.push({0,1});
        while(!pq.empty()){
            auto [d,u]=pq.top();
            pq.pop();
            if(d!=dis[u]) continue;
            for(auto &[v,w]:tu[u]){
                if(f[v]>mid) continue;
                if(dis[u]+w<dis[v]){
                    dis[v]=dis[u]+w;
                    pq.push({dis[v],v});
                }
            }
        }
        return dis[n]<=b;
    };
    int ans=MX;
    while(l<=r){
        int mid=l+(r-l)/2;
        if(chk(mid)){
            ans=min(ans,mid);
            r=mid-1;
        }
        else l=mid+1;
    }
    ans==MX?cout<<"AFK":cout<<ans;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}