/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 1700 | CLIST: 1725 */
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
#define MX LLONG_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
 
using namespace std;

const int N=100010;
const int mod=1e9+7;
int n,m;
vector<int>tu[N];//原图
int a[N];//原图的点权
int dfn[N];//节点u的DFS访问时间戳
int low[N];//u能回溯到的最早栈中节点的时间戳
int tim;//计时器
stack<int>dst;//DFS路径的节点
bool inst[N];
int scc[N];//强连通分量编号
int sccs;//强连通分量数
int sccmn[N];//每块scc中的最小点权
int sccmns[N];//每块scc中的等值最小点权出现的次数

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
        sccmn[sccs]=MX;
        sccmns[sccs]=0;
        while(1){
            int x=dst.top();
            dst.pop();
            inst[x]=false;
            scc[x]=sccs;
            if(a[x]<sccmn[sccs]){
                sccmn[sccs]=a[x];
                sccmns[sccs]=1;
            }
            else if(a[x]==sccmn[sccs]) sccmns[sccs]++;
            if(x==u) break;
        }
    }
}//Tarjan求scc

/*=============...solving...=============*/
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++) cin>>a[i];
    cin>>m;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        tu[u].push_back(v);
    }
    for(int i=1;i<=n;i++){
        if(!dfn[i]) Tarjan(i);
    }//求出所有SCC
    int ans=0;
    int cnt=1;
    for(int i=1;i<=sccs;i++){
        ans+=sccmn[i];
        cnt=(cnt*sccmns[i])%mod;
    }
    cout<<ans<<" "<<cnt%mod;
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