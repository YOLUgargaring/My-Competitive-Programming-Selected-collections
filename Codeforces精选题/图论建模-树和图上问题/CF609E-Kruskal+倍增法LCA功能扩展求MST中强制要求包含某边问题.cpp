/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2100 | CLIST: NaN */
#pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2")
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define ust unsigned short int
#define db long double
#define endl '\n'
#define pii pair<int,int>
#define tri tuple<int,int,int>
#define fr first
#define sc second
#define prque priority_queue 
#define unmap unordered_map
#define unset unordered_set
#define all(x) x.begin(),x.end()
#define rep0(i,l,r) for(int i=l;i<r;i++)
#define rep1(i,l,r) for(int i=l;i<=r;i++)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define range(type,name) for(auto&type:name)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecout(name) for(auto&x:name) cout<<x<<" ";cout<<endl;
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

struct DSU{
    int n;
    vector<int>fa;
    vector<int>sz;
    int cnt;
    DSU(int n):n(n),fa(n+1),sz(n+1,1),cnt(n){
        for(int i=1;i<=n;i++) fa[i]=i;
    }
    int find(int x){//查询|路径压缩
        if(fa[x]==x) return x;
        else return fa[x]=find(fa[x]);
    }
    void unio(int x,int y){//按秩合并|连通块合并
        int fx=find(x);
        int fy=find(y);
        if(fx!=fy){
            if(sz[fx]<sz[fy]) swap(fx,fy);
            fa[fy]=fx;
            sz[fx]+=sz[fy];
        }
        cnt--;
    }
    int size(int x){//集合大小|该点所在连通块大小
        return sz[find(x)];
    }
    int chk(int x,int y){//x和y是否不属于同一集合/连通块
        return find(x)^find(y);
    }
};

struct LCA_BIN{//倍增法LCA
    constexpr static int J=20;
    int n,s;
    vector<vector<pii>>tr;
    vector<array<int,J>>fa;//节点i的第2^j个祖先
    vector<array<int,J>>mxe;//节点i到其第2^j个祖先路径上的最大边权
    vector<int>dep;//节点i的深度
    LCA_BIN(int n):n(n),tr(n+1),fa(n+1),mxe(n+1),dep(n+1,0){
        for(auto&row:fa) row.fill(0);
        for(auto&row:mxe) row.fill(0);
    }
    void add(int u,int v,int w){//建树
        tr[u].push_back({v,w});
        tr[v].push_back({u,w});
    }
    void dfs(int rt,int fnd,int fw){//rt为当前节点,fnd为父节点,fw为父节点到当前节点的边权
        fa[rt][0]=fnd;//第一个祖先就是父节点
        dep[rt]=dep[fnd]+1;//深度等于父节点深度加1
        mxe[rt][0]=fw;//第一个祖先路径上的最大边权就是父节点到当前节点的边权
        for(int i=1;i<J;i++){
            //第2^j个祖先等于第2^(j-1)个祖先的第2^(j-1)个祖先
            fa[rt][i]=fa[fa[rt][i-1]][i-1];
            //第2^j个祖先路径上的最大边权等于第2^(j-1)个祖先路径上的最大边权和第2^(j-1)个祖先的第2^(j-1)个祖先路径上的最大边权的最大值
            mxe[rt][i]=max(mxe[rt][i-1],mxe[fa[rt][i-1]][i-1]);
        }
        for(auto[v,w]:tr[rt]){
            if(v==fnd) continue;
            dfs(v,rt,w);
        }
    }
    void build(int s){//以s为根节点预处理
        this->s=s;
        dfs(s,0,0);
    }
    pii query(int u,int v){//倍增法求u,v的LCA以及u到v路径上的最大边权
        int mx=0;
        if(dep[u]<dep[v]) swap(u,v);//选取较深的节点
        int dif=dep[u]-dep[v];
        for(int i=0;i<J;i++){
            if(dif&(1<<i)){
                mx=max(mx,mxe[u][i]);
                u=fa[u][i];
            }
        }
        if(u==v) return {u,mx};//若此时u=v,则u,v均为它们自己的祖先
        for(int i=J-1;i>=0;i--){
            if(fa[u][i]!=fa[v][i]){
                mx=max({mx,mxe[u][i],mxe[v][i]});
                u=fa[u][i];
                v=fa[v][i];
            }
        }
        mx=max({mx,mxe[u][0],mxe[v][0]});
        return {fa[u][0],mx};
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m;
    cin>>n>>m;
    //求出强制要求有第i条边的情况下的MST的边权之和
    //先求出原图中的MST及其比边权和,设为ans
    //对于每条需要强制含有的边E(u,v,w),答案MST的边权和就为ans+w-max(w:path in u-v){E(u,v,w)}
    //关键在于求出每条边在原图MST中u到v的路径上边权最大的值
    vector<array<int,3>>tr(m);
    rep0(i,0,m) cin>>tr[i][0]>>tr[i][1]>>tr[i][2];
    auto tmp=tr;
    if(n==1){
        rep0(i,0,m) cout<<0<<endl;
        return;//n=1 what?
    }
    sort(all(tr),[](const array<int,3>&a,const array<int,3>&b){return a[2]<b[2];});
    vector<array<int,3>>mst;
    DSU dsu(n);
    int ans=0;
    for(auto&e:tr){//MST构建
        if(dsu.find(e[0])!=dsu.find(e[1])){
            dsu.unio(e[0],e[1]);
            mst.push_back(e);
            ans+=e[2];
        }
    }
    LCA_BIN lca(n);
    for(auto&e:mst) lca.add(e[0],e[1],e[2]);
    lca.build(mst[0][0]);
    rep0(i,0,m){
        auto[lcand,mx]=lca.query(tmp[i][0],tmp[i][1]);//注意原图已经按边权排序
        cout<<ans+tmp[i][2]-mx<<endl;
    }
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    if(Tcase) cin>>T;
	while(T--) solve_by_YOLU();
    return 0;
}
/*Coding by YOLU_gargaring*/