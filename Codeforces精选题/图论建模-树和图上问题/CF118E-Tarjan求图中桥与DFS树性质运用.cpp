/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 2000 | CLIST: 2139 */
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

const int N=100010;
int n,m;
vector<pii>tu[N];//原图,带边的编号
int dfn[N];//节点u的DFS访问时间戳
int low[N];//u能回溯到的最早栈中节点的时间戳
int tim;//计时器
bool brg=false;//标记是否有桥
vector<pii>ans;

void Tarjan(int u,int eg){
    dfn[u]=low[u]=++tim;
    for(auto[v,id]:tu[u]){
        if(!dfn[v]){
            ans.push_back({u,v});//树边定向u->v
            Tarjan(v,id);
            low[u]=min(low[u],low[v]);
            if(low[v]>dfn[u]) brg=true;//判断有桥
        }
        else if(id!=eg&&dfn[v]<dfn[u]){//回边且v是u的祖先,定向u->v
            ans.push_back({u,v});
            low[u]=min(low[u],dfn[v]);
        }
    }
}

/*=============...solving...=============*/
void solve(){
    //Robbins theory:一个无向图能被定向为强连通有向图<=>图是2-边连通的/无桥的
    //判断是否存在桥并定向边
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        tu[u].push_back({v,i});
        tu[v].push_back({u,i});
    }
    Tarjan(1,-1);
    if(brg){
        cout<<0;
        return;
    }
    for(auto[u,v]:ans) cout<<u<<" "<<v<<endl;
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