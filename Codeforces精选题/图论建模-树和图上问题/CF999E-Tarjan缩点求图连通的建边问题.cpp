/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 2000 | CLIST: 1942 */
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

const int N=5010;
int n,m,s;
vector<int>tu[N];//原图
int a[N];//原图的点权
int dfn[N];//节点u的DFS访问时间戳
int low[N];//u能回溯到的最早栈中节点的时间戳
int tim;//计时器
stack<int>dst;//DFS路径的节点
bool inst[N];
int scc[N];//强连通分量编号
int sccs;//强连通分量数
vector<int>sccnd[N];//每块SCC的点

vector<int>ntu[N];//缩点后的新图(为DAG)
int in[N];//用于拓扑排序的入度
bool reach[N];//从s可达的点

void Tarjan(int u){
    dfn[u]=low[u]=++tim;
    dst.push(u);
    inst[u]=true;
    for(int&v:tu[u]){
        if(!dfn[v]){
            Tarjan(v);
            low[u]=min(low[u],low[v]);
        }
        else if(inst[v]) low[u]=min(low[u],dfn[v]);
    }
    if(dfn[u]==low[u]){
        sccs++;
        while(1){
            int x=dst.top();
            dst.pop();
            inst[x]=false;
            scc[x]=sccs;
            sccnd[sccs].push_back(x);
            if(x==u) break;
        }
    }
}//Tarjan求scc

void dfs(int u){
    reach[u]=true;
    for(int v:ntu[u]){
        if(!reach[v]) dfs(v);
    }
}

/*=============...solving...=============*/
void solve(){
    cin>>n>>m>>s;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        tu[u].push_back(v);
    }
    for(int i=1;i<=n;i++){
        if(!dfn[i]) Tarjan(i);
    }//缩点
    for(int u=1;u<=n;u++){
        for(int v:tu[u]){
            if(scc[u]!=scc[v]){
                ntu[scc[u]].push_back(scc[v]);
                in[scc[v]]++;
            }
        }
    }//缩点后重构图
    dfs(scc[s]);//从起点所在的SCC开始DFS标记所有能到的SCC
    int ans=0;
    for(int i=1;i<=sccs;i++){
        if(!reach[i]&&!in[i]) ans++;//该SCC既没被标记又无入度,需建边连接
    }
    cout<<ans;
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