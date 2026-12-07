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

constexpr int N=200010;

int n;
int cl[N];
int scc[N];//强连通分量编号
int sccs;//强连通分量数
int scccl[N];
int dp[N];
int d;//树的直径
vector<int>tu[N];
vector<int>ntu[N];//缩点后的新图

void dfscc(int u,int id){
    scc[u]=id;
    for(int v:tu[u]){
        if(scc[v]==0&&cl[v]==cl[u]) dfscc(v,id);
    }
}//缩点

void dfsdp(int u,int fa){
    for(int v:ntu[u]){
        if(v==fa) continue;
        dfsdp(v,u);
        d=max(d,dp[u]+dp[v]+1);
        dp[u]=max(dp[u],dp[v]+1);   
    }
}//树形DP求树的直径

/*=============...solving...=============*/
void solve(){
    //树中节点有黑白两种颜色,选择一个节点使其周围所有颜色相同的节点变为另一个颜色,求最少涂色多少次使得树中所有节点颜色相同
    //只需要先将每块颜色相同的连通块缩成一个点,再在缩点后的树上求树的直径,答案为(d+1)/2
    cin>>n;
    for(int i=1;i<=n;i++) cin>>cl[i];
    for(int i=1;i<=n-1;i++){
        int u,v;
        cin>>u>>v;
        tu[u].push_back(v);
        tu[v].push_back(u);
    }
    for(int i=1;i<=n;i++){
        if(scc[i]==0){
            sccs++;
            dfscc(i,sccs);
            scccl[sccs]=cl[i];
        }
    }
    for(int u=1;u<=n;u++){
        for(int v:tu[u]){
            if(scc[u]!=scc[v]) ntu[scc[u]].push_back(scc[v]);
        }
    }
    dfsdp(1,0);
    cout<<(d+1)/2;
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