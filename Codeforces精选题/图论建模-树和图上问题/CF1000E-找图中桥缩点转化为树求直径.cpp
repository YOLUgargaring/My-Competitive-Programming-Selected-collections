/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2100 | CLIST: NaN */
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define db long double
#define endl '\n'
#define pii pair<int,int>
#define tri tuple<int,int,int>
#define fr first
#define sc second
#define td third
#define prque priority_queue 
#define all(x) x.begin(),x.end()
#define rep(x,n,t) for(int i=x;i<n;i+=t)
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
 
using namespace std;

const int N=300010;
int n,m;
vector<pii>tu[N];//原图,带边的编号
int dfn[N];//节点u的DFS访问时间戳
int low[N];//u能回溯到的最早栈中节点的时间戳
int tim;//计时器
int scc[N];//强连通分量编号
int sccs;//强连通分量数
bool isbrg[N];//标记是否有桥
int d;//直径大小
int dp[N];
vector<int>ntu[N];//缩点后形成的树

void Tarjan(int u,int eg){
    dfn[u]=low[u]=++tim;
    for(auto[v,id]:tu[u]){
        if(!dfn[v]){
            Tarjan(v,id);
            low[u]=min(low[u],low[v]);
            if(low[v]>dfn[u]) isbrg[id]=true;//判断有桥
        }
        else if(id!=eg) low[u]=min(low[u],dfn[v]);
    }
}//判断桥

void dfscc(int u,int id){
    scc[u]=id;
    for(auto[v,e]:tu[u]){
        if(!scc[v]&&!isbrg[e]) dfscc(v,id);
    }
}//缩点

void dfs(int u,int fa){
    for(int v:ntu[u]){
        if(v==fa) continue;
        dfs(v,u);
        d=max(d,dp[u]+dp[v]+1);
        dp[u]=max(dp[u],dp[v]+1);   
    }
}//求直径

/*=============...solving...=============*/
void solve(){
    //在图中找两点s,t使s->t的路径所有必须经过的边的边权之和最大,边权为1
    //等价于求图的桥的数量,因为桥是必须经过的边,且每条桥的边权为1
    //求桥后缩点形成树,树的直径即为答案
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        tu[u].push_back({v,i});
        tu[v].push_back({u,i});
    }
    for(int i=1;i<=n;i++){
        if(!dfn[i]) Tarjan(i,0);
    }
    for(int i=1;i<=n;i++){
        if(!scc[i]) dfscc(i,++sccs);
    }
    for(int u=1;u<=n;u++){
        for(auto[v,e]:tu[u]){
            if(isbrg[e]){
                if(scc[u]!=scc[v]) ntu[scc[u]].push_back(scc[v]);
            }
        }
    }
    dfs(1,0);
    cout<<d;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    //cin>>T;
	while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/