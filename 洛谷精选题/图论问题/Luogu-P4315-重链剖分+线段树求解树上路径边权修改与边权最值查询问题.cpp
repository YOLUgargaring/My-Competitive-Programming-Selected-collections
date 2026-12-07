// Problem ID: Luogu P4315
// Problem Link: https://www.luogu.com.cn/problem/P4315
//KTN code
// #pragma GCC optimize("O3")
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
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
constexpr long long LMX=LLONG_MAX;
constexpr long long LMN=LLONG_MIN;
constexpr double eps=1e-6;
constexpr long long BIG=1e18;
constexpr int mod=998244353;
// constexpr int mod=1e9+7;
constexpr bool Tcase=0;
/*-------------------------DEFINE WORK END HERE-------------------------*/

struct HLD{//重链剖分,求解树上路径与子树问题时常与线段树结合运用
    int n,s;// 点数/根节点
    vector<vector<int>>tr;// 树邻接表
    vector<int>fa;// fa[u]:节点u的父节点
    vector<int>dep;// dep[u]:节点u的深度
    vector<int>siz;// siz[u]:节点u的子树大小,子树包含根节点u自身
    vector<int>big;// big[u]:节点u的重儿子
    vector<int>top;// top[u]:节点u所在的重链
    vector<int>dfn;// dfn[u]:节点u的dfs序,dfs序重边优先遍历
    vector<int>rnk;// rnk[i]:dfs序编号对应的原树节点编号,rnk[dfn[x]]=x
    vector<int>w;// w[u]:节点u的维护的权值
    int tim;// dfs计时器

    HLD(int n,int s):n(n),s(s){
        tr.assign(n+1,{});
        fa.assign(n+1,0);
        dep.assign(n+1,0);
        siz.assign(n+1,0);
        big.assign(n+1,0);
        top.assign(n+1,0);
        dfn.assign(n+1,0);
        rnk.assign(n+1,0);
        w.assign(n+1,0);
        tim=0;
    }

    void addEdge(int u,int v){
        tr[u].push_back(v);
        tr[v].push_back(u);
    }

    // 第一次dfs求出fa[],dep[],siz[],big[]
    void _DFS_FDB(int u,int f){
        fa[u]=f;
        dep[u]=dep[f]+1;
        siz[u]=1;
        for(int v:tr[u]){
            if(v==f) continue;
            _DFS_FDB(v,u);
            siz[u]+=siz[v];
            if(siz[v]>siz[big[u]]) big[u]=v;
        }
    }

    // 第二次dfs求出top[],dfn[],rnk[]
    void _DFS_HLD(int u,int ftop){
        top[u]=ftop;
        dfn[u]=++tim;
        rnk[tim]=u;
        if(big[u]) _DFS_HLD(big[u],ftop);
        for(int v:tr[u]){
            if(v!=big[u]&&v!=fa[u]) _DFS_HLD(v,v);
        }
    }

    // 重链剖分,构建重链优先遍历的dfs序
    void build(){
        _DFS_FDB(s,0);
        _DFS_HLD(s,s);
    }

    // 查询u,v的最近公共祖先,需先调用build()
    int queryLCA(int u,int v){
        while(top[u]!=top[v]){
            if(dep[top[u]]>dep[top[v]]) u=fa[top[u]];
            else v=fa[top[v]];
        }
        return dep[u]>dep[v]?v:u;
    }
};

struct SegTree{//线段树-区间加/区间赋值/区间最值与区间历史最值查询
    int n;
    struct node{
        int sum;//区间和
        int mx;//最值
        int tmx;//次最值
        int hmx;//历史最值
        int mxcnt;//最值个数
        int mlz;//加法懒标记
        int lz;//覆盖懒标记
        int hmlz;//历史最大加法标记
        int hlz;//历史最大覆盖标记
    };
    vector<node>tree;

    SegTree(int n):n(n){
        tree.assign(n<<2|1,node());
    }

    void pushup(int rt){
        tree[rt].mx=max(tree[rt<<1].mx,tree[rt<<1|1].mx);
        tree[rt].hmx=max(tree[rt<<1].hmx,tree[rt<<1|1].hmx);
    }

    void updateAdd(int rt,int v,int hv){
        tree[rt].hmx=max(tree[rt].hmx,tree[rt].mx+hv);
        tree[rt].mx+=v;
        if(tree[rt].lz==MN){
            tree[rt].hmlz=max(tree[rt].hmlz,tree[rt].mlz+hv);
            tree[rt].mlz+=v;
        }
        else{
            tree[rt].hlz=max(tree[rt].hlz,tree[rt].lz+hv);
            tree[rt].lz+=v;
        }
    }

    void updateCov(int rt,int v,int hv){
        tree[rt].hmx=max(tree[rt].hmx,hv);
        tree[rt].mx=v;
        tree[rt].hlz=max(tree[rt].hlz,hv);
        tree[rt].lz=v;
    }

    void pushdown(int rt,int l,int r){
        updateAdd(rt<<1,tree[rt].mlz,tree[rt].hmlz);
        updateAdd(rt<<1|1,tree[rt].mlz,tree[rt].hmlz);
        tree[rt].mlz=tree[rt].hmlz=0;
        if(tree[rt].lz!=MN||tree[rt].hlz!=MN){
            updateCov(rt<<1,tree[rt].lz,tree[rt].hlz);
            updateCov(rt<<1|1,tree[rt].lz,tree[rt].hlz);
            tree[rt].lz=tree[rt].hlz=MN;
        }
    }

    void build(vector<int>&a,int rt,int l,int r){
        tree[rt].mlz=tree[rt].hmlz=0;
        tree[rt].lz=tree[rt].hlz=MN;
        if(l==r){
            tree[rt].mx=tree[rt].hmx=a[l];
            return;
        }
        int md=(l+r)>>1;
        build(a,rt<<1,l,md);
        build(a,rt<<1|1,md+1,r);
        pushup(rt);
    }
    void build(vector<int>&a){build(a,1,1,n);}

    // 区间加
    void rangeAdd(int rt,int l,int r,int ql,int qr,int v){
        if(ql<=l&&r<=qr) {
            updateAdd(rt,v,max(0LL,v));
            return;
        }
        pushdown(rt,l,r);
        int md=(l+r)>>1;
        if(ql<=md) rangeAdd(rt<<1,l,md,ql,qr,v);
        if(qr>md) rangeAdd(rt<<1|1,md+1,r,ql,qr,v);
        pushup(rt);
    }
    void rangeAdd(int ul,int ur,int v){rangeAdd(1,1,n,ul,ur,v);}

    // 区间所有数赋值为v
    void rangeToV(int rt,int l,int r,int ql,int qr,int v){
        if(ql<=l&&r<=qr){
            updateCov(rt,v,v);
            return;
        }
        pushdown(rt,l,r);
        int md=(l+r)>>1;
        if(ql<=md) rangeToV(rt<<1,l,md,ql,qr,v);
        if(qr>md) rangeToV(rt<<1|1,md+1,r,ql,qr,v);
        pushup(rt);
    }
    void rangeToV(int ul,int ur,int v){rangeToV(1,1,n,ul,ur,v);}

    // 查询区间最值
    int queryMax(int rt,int l,int r,int ql,int qr){
        if(ql<=l&&qr>=r) return tree[rt].mx;
        pushdown(rt,l,r);
        int md=(l+r)>>1;
        int res=MN;
        if(ql<=md) res=max(res,queryMax(rt<<1,l,md,ql,qr));
        if(qr>md) res=max(res,queryMax(rt<<1|1,md+1,r,ql,qr));
        return res;
    }
    int queryMax(int ql,int qr){return queryMax(1,1,n,ql,qr);}

    // 查询区间历史最值
    int queryHmax(int rt,int l,int r,int ql,int qr){
        if(ql<=l&&qr>=r) return tree[rt].hmx;
        pushdown(rt,l,r);
        int md=(l+r)>>1;
        int res=MN;
        if(ql<=md) res=max(res,queryHmax(rt<<1,l,md,ql,qr));
        if(qr>md) res=max(res,queryHmax(rt<<1|1,md+1,r,ql,qr));
        return res;
    }
    int queryHmax(int ql,int qr){return queryHmax(1,1,n,ql,qr);}
};

void ktn(){
    int n;
    cin>>n;
    HLD hld(n,1);
    // 对路径边权进行维护和查询,考虑由树上节点记录边权信息
    // 要使每个节点记录的边权信息唯一,考虑对于每条边及其边权,由其端点深度更深的节点记录其信息
    // 此时HLD的w[]存储每条边的边权,dfn仍对应重边优先遍历的dfs序
    // 对于路径边权单边修改,得出该边对应节点u,直接覆盖[dfn[u],dfn[u]]为w
    // 对于路径边权修改与查询,其路径边权以与节点形成映射,可复用路径点权维护逻辑
    // 但dfn[u]对应边为fa[u]-u,即往链顶上跳过程中,若u跳至LCA,则该边不属于u-v的路径
    // 所以最后u≠v时,应处理[dfn[u]+1,dfn[v]],排除LCA对应父边
    vector<array<int,3>>eg(n+1);
    rep(i,1,n-1){
        int u,v,w;
        cin>>u>>v>>w;
        hld.addEdge(u,v);
        eg[i]={u,v,w};
    }
    hld.build();
    vector<int>egson(n+1);//egson[i]:第i条边对应的节点,边权存在深度较深的点中
    rep(i,1,n-1){
        auto [u,v,w]=eg[i];
        int son=(hld.fa[u]==v?u:v);
        egson[i]=son;
        hld.w[son]=w;
    }
    vector<int>data(n+1);
    for(int i=1;i<=n;i++) data[hld.dfn[i]]=hld.w[i];
    SegTree seg(n);
    seg.build(data);
    auto &fa=hld.fa;
    auto &siz=hld.siz;
    auto &top=hld.top;
    auto &dep=hld.dep;
    auto &dfn=hld.dfn;
    auto changeEdgeW=[&](int k,int w)->void {
        int u=egson[k];
        hld.w[u]=w;
        seg.rangeToV(dfn[u],dfn[u],w);
    };
    auto pathEdgeCover=[&](int u,int v,int w)->void {
        while(top[u]!=top[v]){
            if(dep[top[u]]<dep[top[v]]) swap(u,v);
            seg.rangeToV(dfn[top[u]],dfn[u],w);
            u=fa[top[u]];
        }
        if(dep[u]>dep[v]) swap(u,v);
        if(u!=v) seg.rangeToV(dfn[u]+1,dfn[v],w);
    };
    auto pathEdgeAdd=[&](int u,int v,int w)->void {
        while(top[u]!=top[v]){
            if(dep[top[u]]<dep[top[v]]) swap(u,v);
            seg.rangeAdd(dfn[top[u]],dfn[u],w);
            u=fa[top[u]];
        }
        if(dep[u]>dep[v]) swap(u,v);
        if(u!=v) seg.rangeAdd(dfn[u]+1,dfn[v],w);
    };
    auto queryPathEdgeMax=[&](int u,int v)->int {
        int res=MN;
        while(top[u]!=top[v]){
            if(dep[top[u]]<dep[top[v]]) swap(u,v);
            res=max(res,seg.queryMax(dfn[top[u]],dfn[u]));
            u=fa[top[u]];
        }
        if(dep[u]>dep[v]) swap(u,v);
        if(u!=v) res=max(res,seg.queryMax(dfn[u]+1,dfn[v]));
        return res;
    };
    string op;
    while(cin>>op){
        if(op=="Stop") break;
        if(op=="Change"){
            int k,c;
            cin>>k>>c;
            changeEdgeW(k,c);
        }
        else if(op=="Cover"){
            int u,v,w;
            cin>>u>>v>>w;
            pathEdgeCover(u,v,w);
        }
        else if(op=="Add"){
            int u,v,w;
            cin>>u>>v>>w;
            pathEdgeAdd(u,v,w);
        }
        else if(op=="Max"){
            int u,v;
            cin>>u>>v;
            cout<<queryPathEdgeMax(u,v)<<endl;
        }
    }
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}