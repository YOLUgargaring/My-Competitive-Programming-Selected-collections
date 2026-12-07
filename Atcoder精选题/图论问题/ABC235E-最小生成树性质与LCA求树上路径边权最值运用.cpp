/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1300 | CLIST: NaN */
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

struct tu{
    int x,y,z;
};

constexpr int N=2e5+10;
constexpr int J=20;
int n,m,q;
vector<pii>tr[N];
int p[N];
int fa[N][J];//节点i的第2^j个祖先
int mx[N][J];
int dep[N];//节点i的深度

int find(int x){
    if(p[x]==x) return x;
    else return p[x]=find(p[x]);
}

void unio(int x,int y){
    int rx=find(x);
    int ry=find(y);
    if(rx!=ry) p[rx]=ry;
}//运用并查集判断是否连通

void Kruskal(vector<tu>&G){
    sort(G.begin()+1,G.end(),[](const tu a,const tu b){return a.z<b.z;});
    for(int i=1;i<=m;i++){
        if(find(G[i].x)==find(G[i].y)) continue;//若两点在同一个连通图里不得选此边，否则成环
        unio(G[i].x,G[i].y);//合并此边两端点在同一个连通图
        tr[G[i].x].push_back({G[i].y,G[i].z});
        tr[G[i].y].push_back({G[i].x,G[i].z});
    }
}

void dfs(int rt,int fnd,int w){
    dep[rt]=dep[fnd]+1;//深度等于父节点深度加1
    fa[rt][0]=fnd;
    mx[rt][0]=w;  
    for(int i=1;i<J;i++){
        fa[rt][i]=fa[fa[rt][i-1]][i-1];//第2^j个祖先等于第2^(j-1)个祖先的第2^(j-1)个祖先
        mx[rt][i]=max(mx[rt][i-1],mx[fa[rt][i-1]][i-1]);
    }
    for(auto [v,c]:tr[rt]){
        if(v==fnd) continue;
        dfs(v,rt,c);
    }
}

int MEW(int u,int v){
    int res=0;
    if(dep[u]<dep[v]) swap(u,v);//选取较深的节点
    int dif=dep[u]-dep[v];
    for(int i=0;i<J;i++){
        if(dif&(1<<i)){
            res=max(res,mx[u][i]); 
            u=fa[u][i];
        }
    }
    if(u==v) return res;//若此时u=v,则u,v均为它们自己的祖先
    for(int i=J-1;i>=0;i--){
        if(fa[u][i]!=fa[v][i]){
            res=max({res,mx[u][i],mx[v][i]});
            u=fa[u][i];
            v=fa[v][i];
        }
    }
    return max({res,mx[u][0],mx[v][0]});
}//u,v路径上最大的边权

/*=============...solving...=============*/
void solve(){
    cin>>n>>m>>q;
    vector<tu>G(m+1); 
    for(int i=1;i<=n;i++) p[i]=i;
    for(int i=1;i<=m;i++) cin>>G[i].x>>G[i].y>>G[i].z;
    Kruskal(G);
    dfs(1,0,0);
    while(q--){
        int u,v,w;
        cin>>u>>v>>w;
        int mxe=MEW(u,v);
        mxe>w?cout<<"Yes"<<endl:cout<<"No"<<endl;
    }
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