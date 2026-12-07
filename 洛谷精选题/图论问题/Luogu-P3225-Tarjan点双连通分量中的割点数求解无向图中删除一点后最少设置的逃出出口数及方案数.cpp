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

struct SCC_VBCC{//Tarjan算法求割点与点双连通分量
    int n,m;//点数/变数
    int tim;//DFS计时器
    vector<vector<pair<int,int>>>tu;//原无向图tu[u]:{v,id}
    vector<int>dfn;//dfn[u]:节点u第一次被DFS访问的时间戳
    vector<int>low;//low[u]:节点u能回溯到的最早栈中节点的时间戳
    int cutcnt;//割点数
    vector<bool>cut;//cut[u]:标记点u是否为割点
    vector<pair<int,int>>stk;//边栈
    int vbcnt;//点双连通分量数
    vector<vector<int>>vbccnd;//点双连通分量列表
    vector<int>vis;//分量编号去重,避免同一点反复加入同一点双连通分量

    SCC_VBCC(int n):n(n),m(0),tim(0),vbcnt(0),cutcnt(0),
                    tu(n+1),dfn(n+1),low(n+1),cut(n+1),vis(n+1){}

    void add(int u,int v){//向图中添加一边u-v
        m++;
        tu[u].push_back({v,m});
        tu[v].push_back({u,m});
    }

    void Tarjan(int u,int fa){//核心Tarjan算法递归求解割点与边双连通分量,fa为父边编号
        dfn[u]=low[u]=++tim;
        int son=0;//子树数量
        for(auto [v,id]:tu[u]){
            if(!dfn[v]){
                son++;
                stk.push_back({u,v});
                Tarjan(v,id);
                low[u]=min(low[u],low[v]);
                if(low[v]>=dfn[u]){//一个点双连通分量已闭合
                    if(fa!=-1) cut[u]=1;
                    vbcnt++;
                    vbccnd.push_back({});
                    while(1){//持续弹出边栈栈顶边直到树边u-v,这些边构成一个完整的VBCC
                        auto [x,y]=stk.back();
                        stk.pop_back();
                        if(vis[x]!=vbcnt){
                            vis[x]=vbcnt;
                            vbccnd.back().push_back(x);
                        }
                        if(vis[y]!=vbcnt){
                            vis[y]=vbcnt;
                            vbccnd.back().push_back(y);
                        }
                        if(x==u&&y==v) break;
                    }
                }
            }
            else if(id!=fa&&dfn[v]<dfn[u]){//只把指向祖先的回边压栈
                stk.push_back({u,v});
                low[u]=min(low[u],dfn[v]);
            }
        }
        if(fa==-1&&son>=2) cut[u]=1;
    }

    void build(){//求无向图中的割点与点双连通分量
        for(int i=1;i<=n;i++){
            if(!dfn[i]){
                Tarjan(i,-1);
                if(tu[i].empty()){//孤立的单个点也为一个点双连通分量
                    vbcnt++;
                    vbccnd.push_back({i});
                }
            }
        }
    }

    bool isCut(int u){//查询节点u是否为割点,需先调用build()
        return cut[u];
    }

    vector<int> getCuts(){//按节点编号从小到大返回所有割点
        vector<int>res;
        for(int i=1;i<=n;i++){
            if(cut[i]){
                cutcnt++;
                res.push_back(i);
            }
        }
        return res;
    }

    vector<vector<int>> getAllVBCC(){
        return vbccnd;
    }
};

int m,id;

void ktn(){
    id++;
    int n=0;
    vector<pii>eg;
    rep(i,1,m){
        int u,v;
        cin>>u>>v;
        n=max({n,u,v});
        eg.push_back({u,v});
    }
    SCC_VBCC G(n);
    for(auto[u,v]:eg) G.add(u,v);
    // 由于原图连通,在点双连通分量中,割点可以作为一个点双到另一个点双的中转点,点双之间通过割点"连接"
    // 若一个点双中不存在割点,则原图为一整个点双,无其他点双,需要最少两个出口以免出口坍塌发生
    // 若一个点双中只有一个割点,则若割点坍塌就无法前往其它点双,该点双内需设置至少一个出口
    // 若一个点双中至少有两个割点,则随便坍塌哪个点都可以逃往另一个点双,无需设置出口
    // 对于两个出口设置,则有C(n,2)种方案,一个出口则n-1个方案,每个点双方案数相乘得出答案
    int chuko=0;
    int ans=1;
    G.build();
    vector<vector<int>>vbcc=G.getAllVBCC();
    for(auto cc:vbcc){
        int s=cc.size();
        int cut=0;
        for(int u:cc) cut+=G.isCut(u);
        if(cut==0){
            chuko+=2;
            ans*=s*(s-1)/2;//C(n,2)
        }
        else if(cut==1){
            chuko++;
            ans*=(s-1);
        }
    }
    cout<<"Case "<<id<<": "<<chuko<<" "<<ans<<endl;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(cin>>m&&m) ktn();
    return 0;
}