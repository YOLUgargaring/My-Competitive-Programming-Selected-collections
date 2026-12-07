/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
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

constexpr int N=5e5+10;
constexpr int J=20;
int n,m,s;//节点数/询问数/根节点
vector<int>tr[N];
int fa[N][J];//节点i的第2^j个祖先
int dep[N];//节点i的深度

void dfs(int rt,int fnd){//rt为当前节点,fnd为父节点
    fa[rt][0]=fnd;//第一个祖先就是父节点
    dep[rt]=dep[fnd]+1;//深度等于父节点深度加1
    for(int i=1;i<J;i++){
        fa[rt][i]=fa[fa[rt][i-1]][i-1];//第2^j个祖先等于第2^(j-1)个祖先的第2^(j-1)个祖先
    }
    for(int v:tr[rt]){
        if(v==fnd) continue;
        dfs(v,rt);
    }
}//dfs预处理出fa和dep数组

int LCA(int u,int v){
    int res=0;
    if(dep[u]<dep[v]) swap(u,v);//选取较深的节点
    int dif=dep[u]-dep[v];
    for(int i=0;i<J;i++){
        if(dif&(1<<i)) u=fa[u][i];
    }
    if(u==v) return u;//若此时u=v,则u,v均为它们自己的祖先
    for(int i=J-1;i>=0;i--){
        if(fa[u][i]!=fa[v][i]){
            u=fa[u][i];
            v=fa[v][i];
        }
    }
    return fa[u][0];
}//倍增法求u,v的LCA

/*=============...solving...=============*/
void solve(){
    cin>>n;
    int x,y;
    memset(fa,0,sizeof(fa));
    memset(dep,0,sizeof(dep));
    for(int i=1;i<=n;i++) tr[i].clear();
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        tr[u].push_back(v);
        tr[v].push_back(u);
    }
    cin>>x>>y;
    dfs(1,0);
    int trdep=0;
    int trwid=0;
    int lca=LCA(x,y);
    map<int,int>mp;
    for(int i=1;i<=n;i++){
        trdep=max(trdep,dep[i]);//树深度即为dep[u]中最大的
        mp[dep[i]]++;
    }
    for(auto[l,r]:mp) trwid=max(trwid,r);//树宽度即为dep[u]中最高的频率
    //从父节点向子节点走距离为1，从子节点向父节点走距离为2
    //d'(u,v) = 2d(u,LCA(u,v))+d(v,LCA(u,v)) = 2(h(u)+h(LCA(u,v))-2h(LCA(u,v)))+h(v)+h(LCA(u,v))-2h(LCA(u,v))
    //d'(u,v) = 2(h(u)-h(LCA(u,v)))+h(v)-h(LCA(u,v));
    int ans=2*(dep[x]-dep[lca])+dep[y]-dep[lca];
    cout<<trdep<<endl<<trwid<<endl<<ans;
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