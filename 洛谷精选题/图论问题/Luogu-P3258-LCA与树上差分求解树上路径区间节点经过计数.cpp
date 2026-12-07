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
    vector<vector<int>>tr;
    vector<array<int,J>>fa;//节点i的第2^j个祖先
    vector<int>dep;//节点i的深度
    vector<int>order;//dfs序

    LCA_BIN(int n):n(n),tr(n+1),fa(n+1),dep(n+1,0){
        for(auto&row:fa) row.fill(0);
        order.reserve(n);
    }

    void add(int u,int v){//建树
        tr[u].push_back(v);
        tr[v].push_back(u);
    }
    
    void dfs(int rt,int fnd){//rt为当前节点,fnd为父节点
        fa[rt][0]=fnd;//第一个祖先就是父节点
        dep[rt]=dep[fnd]+1;//深度等于父节点深度加1
        order.push_back(rt);
        for(int i=1;i<J;i++){
            fa[rt][i]=fa[fa[rt][i-1]][i-1];//第2^j个祖先等于第2^(j-1)个祖先的第2^(j-1)个祖先
        }
        for(int v:tr[rt]){
            if(v==fnd) continue;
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
        return dep[u]+dep[v]-2*dep[lca];//dis(u,v)=h[u]+h[v]-h[LCA(u,v)]
    }
};

void ktn(){
    int n;
    cin>>n;
    vector<int>a(n+1);
    rep(i,1,n) cin>>a[i];
    // 没走到一个点路径为a[i]->a[i+1],则考虑为该路径上每个点的点权+1(初始为0)
    // 每个路径枚举+1必TLE,考虑区间修改的差分做树上差分,最后仿照差分前缀和将子节点差分贡献累加给父节点
    // 树上差分步骤:
    // d[u]++,d[v]++,d[LCA(u,v)]--,d[fa(LCA(u,v))]--
    // 若u,v的LCA为根节点则不执行第四步
    // 相邻路径的交界点处会重复计数,所以需将a[2]至a[n]的答案-1
    LCA_BIN lca(n);
    rep(i,1,n-1){
        int u,v;
        cin>>u>>v;
        lca.add(u,v);
    }    
    lca.build(1);
    vector<int>ans(n+2);
    rep(i,1,n-1){
        ans[a[i]]++;
        ans[a[i+1]]++;
        int l=lca.query(a[i],a[i+1]);
        ans[l]--;
        if(lca.fa[l][0]) ans[lca.fa[l][0]]--;
    }
    vector<int>ord=lca.order;
    reverse(all(ord));
    for(int u:ord){
        if(lca.fa[u][0]) ans[lca.fa[u][0]]+=ans[u];
    }
    rep(i,2,n) ans[a[i]]--;
    rep(i,1,n) cout<<ans[i]<<endl;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}