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

struct LCA_BIN{//倍增法LCA
    constexpr static int J=20;
    int n,s;
    vector<vector<pii>>tr;
    vector<array<int,J>>fa;//节点i的第2^j个祖先
    vector<int>dep;//节点i的深度
    vector<int>order;//dfs序
    vector<int>sum;//sum[u]:节点u到根节点的边权之和(路径长度)
    vector<int>wfau;//wfau[u]:fa[u][0]-u的边权

    LCA_BIN(int n):n(n),tr(n+1),fa(n+1),dep(n+1,0),sum(n+1,0),wfau(n+1){
        for(auto&row:fa) row.fill(0);
        order.reserve(n);
    }

    void add(int u,int v,int w){//建树,无边权值w默认传入1
        tr[u].push_back({v,w});
        tr[v].push_back({u,w});
    }
    
    void dfs(int rt,int fnd){//rt为当前节点,fnd为父节点
        fa[rt][0]=fnd;//第一个祖先就是父节点
        dep[rt]=dep[fnd]+1;//深度等于父节点深度加1
        order.push_back(rt);
        for(int i=1;i<J;i++){
            fa[rt][i]=fa[fa[rt][i-1]][i-1];//第2^j个祖先等于第2^(j-1)个祖先的第2^(j-1)个祖先
        }
        for(auto [v,w]:tr[rt]){
            if(v==fnd) continue;
            wfau[v]=w;
            sum[v]=sum[rt]+w;
            dfs(v,rt);
        }
    }

    void build(int s){//以s为根节点预处理
        this->s=s;
        dfs(s,0);
    }

    int query(int u,int v){//倍增法求u,v的LCA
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
    }

    int dis(int u,int v){//查询节点u,v之间的距离(边权默认为1)
        int lca=query(u,v);
        return sum[u]+sum[v]-2*sum[lca];//dis(u,v)=h[u]+h[v]-h[LCA(u,v)]
    }
};

void ktn(){
    int n,m;
    cin>>n>>m;
    // 将一条边的边权改为0使所有计划路径的路径长度最大值最小化,考虑二分答案
    // 二分答案x,即二分判定为是否存在一边,将其权值改为0后,所有计划路径的长度都不超过x
    // 对于d≤x的计划路径,不需做任何处理,只需关注d>x的计划路径
    // 设原始计划路径中的最长路径长度为D,若一条位于长度为D的计划路径上的边边权为w,则需D-w≤x
    // 即w≥D-x,即二分判定的条件为存在一边位于每一条d>x的计划路径且其边权w≥D-x
    // 关键在于找出所有d≥x的计划路径的公共边,考虑LCA与树上边差分
    // 设diff[u]为经过边fa[u]-u的计划路径数,则对于一条路径u-v,其边差分为diff[u]++,diff[v]++,diff[LCA(u,v)]-=2
    // 对于每条计划路径进行差分后向上累加至父节点,若有c条路径的d>x,若diff[u]=c,则边fa[u]-u是所有d>x的计划路径的公共边
    // 若此时该fa[u]-u边w满足w≥D-x,则check(x)=true
    LCA_BIN lca(n);
    rep(i,1,n-1){
        int u,v,w;
        cin>>u>>v>>w;
        lca.add(u,v,w);
    }
    lca.build(1);
    vector<int>dis(m+1);
    vector<int>uu(m+1);
    vector<int>vv(m+1);
    vector<int>luv(m+1);
    int D=0;
    rep(i,1,m){
        cin>>uu[i]>>vv[i];
        int d=lca.dis(uu[i],vv[i]);
        luv[i]=lca.query(uu[i],vv[i]);
        dis[i]=d;
        D=max(D,d);
    }
    auto chk=[&](int x)->bool {
        vector<int>diff(n+1);
        int c=0;
        rep(i,1,m){
            if(dis[i]<=x) continue;
            c++;
            diff[uu[i]]++;
            diff[vv[i]]++;
            diff[luv[i]]-=2;
        }
        if(c==0) return true;
        irep(i,n-1,0){
            int u=lca.order[i];
            if(lca.fa[u][0]) diff[lca.fa[u][0]]+=diff[u];
        }
        rep(i,1,n){
            if(lca.fa[i][0]&&diff[i]==c&&lca.wfau[i]>=D-x) return true;
        }
        return false;
    };
    int l=0,r=D;
    while(l<r){
        int mid=l+(r-l)/2;
        if(chk(mid)) r=mid;
        else l=mid+1;
    }
    cout<<l;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}