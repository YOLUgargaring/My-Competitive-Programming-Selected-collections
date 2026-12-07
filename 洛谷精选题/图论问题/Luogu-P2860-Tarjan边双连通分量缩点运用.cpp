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

struct SCC_B{//Tarjan求割边(桥)/无向图重定向为强连通图方案/边双连通分量
    int n,m;//点数/边数
    int tim;//DFS计时器
    bool brg;//是否存在桥
    vector<vector<tuple<int,int,int>>>tu;//原无向图tu[u]:{v,w,id}
    vector<int>dfn;//dfn[u]:节点u第一次被DFS访问的时间戳
    vector<int>low;//low[u]:节点u能回溯到的最早栈中节点的时间戳
    vector<tuple<int,int,int>>bridge;//所有割边{u,v,w},每对按小端点在前保存
    vector<bool>isbrg;//isbrg[i]:第i条边是否为桥
    vector<pair<int,int>>reg;//可被重新定向为强连通的方案(u->v边对),存在桥时应不作为方案输出
    vector<int>bcc;//bcc[u]:点u所属边双连通分量
    vector<vector<int>>bccnd;//bccnd[i]:第i个边双连通分量所包含的点
    int cnt;//原无向图连通分量数
    int bcnt;//原无向图边双连通分量数
    vector<int>deg;//边双连通分量缩点后的新图每个点的度数
    vector<vector<int>>ntu;//边双连通分量缩点后的新图,应为森林或树

    SCC_B(int n):n(n),m(0),tim(0),brg(false),cnt(0),bcnt(0),tu(n+1),
                dfn(n+1),low(n+1),bcc(n+1),bccnd(n+1),deg(n+1),ntu(n+1){}

    void add(int u,int v,int w){//图中添加一条无向边u-v并编号
        m++;
        tu[u].push_back({v,w,m});
        tu[v].push_back({u,w,m});
    }

    void Tarjan(int u,int eg){//核心Tarjan算法找桥
        dfn[u]=low[u]=++tim;
        for(auto[v,w,id]:tu[u]){
            if(!dfn[v]){
                reg.push_back({u,v});//树边定向u->v
                Tarjan(v,id);
                low[u]=min(low[u],low[v]);
                if(low[v]>dfn[u]){//判断有桥
                    brg=true;
                    isbrg[id]=true;
                    bridge.push_back({min(u,v),max(u,v),w});
                }
            }
            else if(id!=eg&&dfn[v]<dfn[u]){//回边且v是u的祖先,定向u->v
                reg.push_back({u,v});
                low[u]=min(low[u],dfn[v]);
            }
        }
    }

    void build(){//计算割边和定向方案
        tim=0;
        brg=false;
        fill(dfn.begin(),dfn.end(),0);
        fill(low.begin(),low.end(),0);
        isbrg.assign(m+1,false);
        bridge.clear();
        reg.clear();
        reg.reserve(m);
        for(int i=1;i<=n;i++){
            if(!dfn[i]){
                cnt++;
                Tarjan(i,-1);
            }
        }
    }

    void bccDfs(int u){
        bcc[u]=bcnt;
        for(auto [v,w,id]:tu[u]){
            if(isbrg[id]) continue;//u-v边是桥,v不和u在同一双连通分量
            if(bcc[v]) continue;//v已分配至一双连通分量
            bccDfs(v);
        }
    }

    void buildBCC(){//构造双连通分量,需先调用build()求出图中桥
        for(int i=1;i<=n;i++){
            if(!bcc[i]){
                bcnt++;
                bccDfs(i);
            }
        }
    }

    void rebuild(){//根据边双连通分量缩点,需先调用buildBCC求边双连通分量
        for(int u=1;u<=n;u++){
            for(auto [v,w,id]:tu[u]){
                int bu=bcc[u];
                int bv=bcc[v];
                if(bu!=bv){
                    ntu[bu].push_back(bv);
                    deg[bu]++;
                }
            }
        }
    }

    void allBuild(){//一步到位求割边,边双连通分量,边双连通分量缩点
        build();
        buildBCC();
        rebuild();
    }

    vector<vector<int>> getAllBCC(){
        for(int i=1;i<=n;i++) bccnd[bcc[i]].push_back(i);
        vector<vector<int>>res;
        for(int i=1;i<=bcnt;i++) res.push_back(bccnd[i]);
        return res;
    }
};

void ktn(){
    int n,m;
    cin>>n>>m;
    // 图中任意两点需要至少两条路径,则不能存在桥
    // 若存在桥,则桥的两端点间只有一条路径,即求添加最少边使得图中无桥
    // 考虑先求出图中边双连通分量,一个边双连通分量中无桥,不需添加边
    // 考虑将图中边双连通分量进行缩点,缩点后应为森林或树
    // 对于缩点后为树的情况,若其叶子节点数为x,需添加的最少边应为ceil(x/2)
    SCC_B G(n);
    while(m--){
        int u,v;
        cin>>u>>v;
        G.add(u,v,1);
    }
    G.allBuild();
    int x=0;
    rep(i,1,G.bcnt) x+=(G.deg[i]==1);
    cout<<(x+1)/2;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}