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

struct SCC_S{//Tarjan求强连通分量,缩点后将原图重构为DAG
    int n;//原图节点数
    vector<vector<int>>tu;//原有向图
    vector<int>w;//原图点权
    vector<int>dfn;//dfn[u]:节点u第一次被DFS访问的时间戳
    vector<int>low;//low[u]:节点u能回溯到的最早栈中节点的时间戳
    int tim;//DFS计时器
    stack<int>dst;//存储当前尚未确定所属SCC的节点
    vector<bool>inst;//inst[u]:节点u当前是否在栈dst中
    vector<int>scc;//scc[u]:原图节点u所属的强连通分量编号
    int sccs;//强连通分量总数
    vector<int>sccw;//sccw[i]:第i个强连通分量中所有原节点的点权和
    vector<vector<int>>ntu;//缩点后的新图DAG,强连通分量作为节点
    vector<vector<int>>sccnd;//sccnd[i]:第i个强连通分量中包含的点
    vector<int>in;//缩点后各节点的入度,用于拓扑排序
    vector<int>out;//缩点后各节点的出度
    vector<int>dp;//dp[i]:DAG中以第i个SCC结尾的路径最大点权和

    SCC_S(int n):n(n),tu(n+1),w(n+1),dfn(n+1),low(n+1),tim(0),inst(n+1,false),
               scc(n+1),sccs(0),sccw(n+1),ntu(n+1),sccnd(n+1),in(n+1),out(n+1),dp(n+1){}

    void setW(int u,int v){//设置原图节点u的点权为v
        w[u]=v;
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
                sccw[sccs]+=w[x];//同一SCC缩成一个点,点权为内部原节点点权和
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
        for(int i=1;i<=n;i++){
            if(!dfn[i]) Tarjan(i);//原图可能不连通,每个未访问节点都要作为DFS起点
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
    int n;
    cin>>n;
    SCC_S G(n);
    // 对于问题1,需要最少从多少个缩点后的起点开始遍历整个缩点图,即缩点后的DAG中入度为0的点数
    // 对于问题2,即求最少需要在缩点后的DAG添加多少条边使整个缩点DAG变为强连通图
    // 对于一个强连通图,任意两点可以互相到达,则不能出现入度为0或出度为0的点,这样的点无法和其它点互相到达
    // 即需要为DAG中每个入度为0的源点加上能到它的边,为每个出度为0的汇点加上能走向其它点的边
    // 一条有向边可以连接汇点->源点,若使用最少的有向边使DAG强连通,则最少的边数即为源点数量与汇点数量的较大值
    rep(i,1,n){
        int x;
        while(cin>>x&&x) G.add(i,x);
    }
    G.build();
    int s=0;
    int t=0;
    rep(i,1,G.sccs){
        s+=(G.in[i]==0);
        t+=(G.out[i]==0);
    }
    cout<<s<<endl;
    (G.sccs==1)?cout<<0:cout<<max(s,t);
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}