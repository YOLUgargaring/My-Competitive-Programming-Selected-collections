// #pragma GCC optimize("O3")
//KTN code
#include<bits/stdc++.h>
#define int long long int
#define pii pair<int,int>
#define pque priority_queue 
#define umap unordered_map
#define uset unordered_set
#define endl '\n'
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

struct SCC_S{//Tarjan求强连通分量,缩点后将原图重构为DAG
    int n;//原图节点数
    vector<vector<int>>tu;//原有向图
    vector<int>w;
    vector<int>v;
    vector<int>dfn;//dfn[u]:节点u第一次被DFS访问的时间戳
    vector<int>low;//low[u]:节点u能回溯到的最早栈中节点的时间戳
    int tim;//DFS计时器
    stack<int>dst;//存储当前尚未确定所属SCC的节点
    vector<bool>inst;//inst[u]:节点u当前是否在栈dst中
    vector<int>scc;//scc[u]:原图节点u所属的强连通分量编号
    int sccs;//强连通分量总数
    vector<int>sccw;
    vector<int>sccv;
    vector<int>sccminw;//sccminw[i]:第i个强连通分量中所有原节点的点权中的最小值
    vector<int>sccmaxw;//sccmaxw[i]:第i个强连通分量中所有原节点的点权中的最大值
    vector<vector<int>>ntu;//缩点后的新图DAG,强连通分量作为节点
    vector<vector<int>>sccnd;//sccnd[i]:第i个强连通分量中包含的点
    vector<int>in;//缩点后各节点的入度,用于拓扑排序
    vector<int>out;//缩点后各节点的出度
    vector<int>dp;//dp[i]:DAG中以第i个SCC结尾的路径最大点权和

    SCC_S(int n):n(n),tu(n+1),w(n+1),v(n+1),dfn(n+1),low(n+1),tim(0),inst(n+1,false),
               scc(n+1),sccs(0),sccw(n+1),sccv(n+1),ntu(n+1),sccnd(n+1),in(n+1),out(n+1),dp(n+1){}

    void setW(int u,int v){//设置原图节点u的点权为v
        w[u]=v;
    }
    
    void setV(int u,int t){
        v[u]=t;
    }

    void add(int u,int v){//向原有向图中添加一条u->v的边
        tu[u].push_back(v);
    }

    void Tarjan(int u){//从节点u开始DFS,求出其所在的强连通分量
        dfn[u]=low[u]=++tim;
        dst.push(u);
        inst[u]=true;
        for(int v:tu[u]){
            if(!dfn[v]){//v未被访问,继续向下DFS
                Tarjan(v);
                low[u]=min(low[u],low[v]);
            }
            else if(inst[v]){
                //v已访问且仍在栈中,说明u可以沿返祖边回到v
                low[u]=min(low[u],dfn[v]);
            }
        }
        if(dfn[u]==low[u]){//u是当前强连通分量在DFS树中的根
            sccs++;
            while(1){
                int x=dst.top();
                dst.pop();
                inst[x]=false;
                scc[x]=sccs;
                sccw[sccs]+=w[x];
                sccv[sccs]+=v[x];
                sccminw[sccs]=min(sccminw[sccs],w[x]);
                sccmaxw[sccs]=max(sccmaxw[sccs],w[x]);
                sccnd[sccs].push_back(x);
                if(x==u) break;
            }
        }
    }

    void rebuild(){//根据scc编号将原图缩点并重构为DAG
        for(int u=1;u<=n;u++){
            for(int v:tu[u]){
                int su=scc[u];
                int sv=scc[v];
                if(su!=sv){//同一SCC内部的边在缩点后不需要保留
                    ntu[su].push_back(sv);
                    in[sv]++;
                    out[su]++;
                }
            }
        }
    }

    void build(){//对整张图求SCC并完成缩点;调用DAGDP,SCC查询前必须先调用本函数
        sccmaxw.assign(n+1,LLONG_MIN);
        sccminw.assign(n+1,LLONG_MAX);
        for(int i=1;i<=n;i++){
            if(!dfn[i]) Tarjan(i);
        }
        rebuild();
    }

    int DAGDP(){//在缩点后的DAG上进行拓扑DP,返回路径点权和最大值
        queue<int>q;
        vector<int>deg=in;
        for(int i=1;i<=sccs;i++){
            dp[i]=sccw[i];//一条路径可以直接从当前SCC开始
            if(deg[i]==0) q.push(i);
        }
        while(!q.empty()){
            int u=q.front();
            q.pop();
            for(int v:ntu[u]){
                dp[v]=max(dp[v],dp[u]+sccw[v]);
                deg[v]--;
                if(deg[v]==0) q.push(v);
            }
        }
        int ans=0;
        for(int i=1;i<=sccs;i++) ans=max(ans,dp[i]);
        return ans;
    }

    int getSCC(int u){//查询原图节点u所属的强连通分量编号,需先调用build()
        return scc[u];
    }

    vector<vector<int>> getAllSCC(){
        vector<vector<int>>res;
        for(int i=1;i<=sccs;i++) res.push_back(sccnd[i]);
        return res;
    }
};

void ktn(){
    int n,M;
    cin>>n>>M;
    // 每个软件i最多依赖一个软件d[i],则建图后必然为森林或基环森林,缩点后必为森林
    // 对原图缩点后做树上背包DP即可
    SCC_S G(n);
    rep(i,1,n){
        int x;
        cin>>x;
        G.setW(i,x);
    }
    rep(i,1,n){
        int x;
        cin>>x;
        G.setV(i,x);
    }
    rep(i,1,n){
        int u;
        cin>>u;
        if(u==0) continue;
        G.add(u,i);
    }
    G.build();
    vector<vector<int>>tr=G.ntu;
    rep(i,1,G.sccs){
        if(G.in[i]==0) tr[0].push_back(i);//虚拟根节点连接森林所有根
    }
    vecgrid(int,dp,G.sccs+1,M+1,0);
    vector<int>wi(n+1);
    vector<int>vi(n+1);
    rep(i,1,G.sccs){
        wi[i]=G.sccw[i];
        vi[i]=G.sccv[i];
    }
    auto dfs=[&](auto&&self,int u)->void {
        int cap=M-wi[u];//子树的容量上限
        for(int v:tr[u]){
            self(self,v);
            irep(j,cap,0){//分组背包
                rep(k,0,j) dp[u][j]=max(dp[u][j],dp[u][j-k]+dp[v][k]);
            }
        }
        irep(j,M,wi[u]) dp[u][j]=dp[u][j-wi[u]]+vi[u];//加上u本身
        rep(j,0,min(M,wi[u]-1)) dp[u][j]=0;//放不下u,整个子树不能选
    };
    dfs(dfs,0);
    cout<<dp[0][M]<<endl;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}