// Problem ID: Luogu P2590
// Problem Link: https://www.luogu.com.cn/problem/P2590
//KTN code
// #pragma GCC optimize("O3")
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 long long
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
    vector<int>w;// w[u]:节点u的点权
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

class SegTreeBeats{//吉司机线段树:区间加/区间取min/查询区间和/查询区间最大值/查询区间历史最大值
private:
    static constexpr i64 NINF=numeric_limits<i64>::lowest()/4;//负无穷

    struct Node{
        i64 sum=0;//区间和
        i64 mx=NINF;//区间最大值
        i64 se=NINF;//区间严格次大值
        i64 hmx=NINF;//区间历史最大值
        int mxcnt=0;//最大值个数
        i64 mlazy=0;//当前最大值的加法标记
        i64 lazy=0;//当前非最大值的加法标记
        i64 hmlazy=0;//最大值加法标记的历史最大前缀
        i64 hlazy=0;//非最大值加法标记的历史最大前缀
    };

    int n;
    vector<Node>tree;

    void pushup(int rt){
        Node &p=tree[rt];
        Node &l=tree[rt<<1];
        Node &r=tree[rt<<1|1];
        p.sum=l.sum+r.sum;
        p.hmx=max(l.hmx,r.hmx);
        if(l.mx==r.mx){
            p.mx=l.mx;
            p.mxcnt=l.mxcnt+r.mxcnt;
            p.se=max(l.se,r.se);
        }
        else if(l.mx>r.mx){
            p.mx=l.mx;
            p.mxcnt=l.mxcnt;
            p.se=max(l.se,r.mx);
        }
        else{
            p.mx=r.mx;
            p.mxcnt=r.mxcnt;
            p.se=max(l.mx,r.se);
        }
    }

    void apply(int rt,int l,int r,i64 maxAdd,i64 otherAdd,i64 histMaxAdd,i64 histOtherAdd){
        Node &p=tree[rt];
        p.sum+=maxAdd*p.mxcnt+otherAdd*(r-l+1-p.mxcnt);
        p.hmx=max(p.hmx,p.mx+histMaxAdd);
        p.hmlazy=max(p.hmlazy,p.mlazy+histMaxAdd);
        p.hlazy=max(p.hlazy,p.lazy+histOtherAdd);
        p.mx+=maxAdd;
        if(p.se!=NINF) p.se+=otherAdd;
        p.mlazy+=maxAdd;
        p.lazy+=otherAdd;
    }

    void pushdown(int rt,int l,int r){
        int md=(l+r)>>1;
        i64 childMax=max(tree[rt<<1].mx,tree[rt<<1|1].mx);
        if(tree[rt<<1].mx==childMax){
            apply(rt<<1,l,md,tree[rt].mlazy,tree[rt].lazy,tree[rt].hmlazy,tree[rt].hlazy);
        }
        else{
            apply(rt<<1,l,md,tree[rt].lazy,tree[rt].lazy,tree[rt].hlazy,tree[rt].hlazy);
        }
        if(tree[rt<<1|1].mx==childMax){
            apply(rt<<1|1,md+1,r,tree[rt].mlazy,tree[rt].lazy,tree[rt].hmlazy,tree[rt].hlazy);
        }
        else{
            apply(rt<<1|1,md+1,r,tree[rt].lazy,tree[rt].lazy,tree[rt].hlazy,tree[rt].hlazy);
        }
        tree[rt].mlazy=tree[rt].lazy=0;
        tree[rt].hmlazy=tree[rt].hlazy=0;
    }

    void build(const vector<i64>&a,int rt,int l,int r){
        if(l==r){
            tree[rt].sum=tree[rt].mx=tree[rt].hmx=a[l];
            tree[rt].se=NINF;
            tree[rt].mxcnt=1;
            return;
        }
        int md=(l+r)>>1;
        build(a,rt<<1,l,md);
        build(a,rt<<1|1,md+1,r);
        pushup(rt);
    }

    //Operations:
    void rangeAdd(int rt,int l,int r,int ql,int qr,i64 value){//区间加
        if(ql<=l&&r<=qr){
            apply(rt,l,r,value,value,value,value);
            return;
        }
        pushdown(rt,l,r);
        int md=(l+r)>>1;
        if(ql<=md) rangeAdd(rt<<1,l,md,ql,qr,value);
        if(qr>md) rangeAdd(rt<<1|1,md+1,r,ql,qr,value);
        pushup(rt);
    }

    void rangeChmin(int rt,int l,int r,int ql,int qr,i64 value){//区间取min
        if(value>=tree[rt].mx) return;
        if(ql<=l&&r<=qr&&value>tree[rt].se){
            i64 delta=value-tree[rt].mx;
            apply(rt,l,r,delta,0,delta,0);
            return;
        }
        pushdown(rt,l,r);
        int md=(l+r)>>1;
        if(ql<=md) rangeChmin(rt<<1,l,md,ql,qr,value);
        if(qr>md) rangeChmin(rt<<1|1,md+1,r,ql,qr,value);
        pushup(rt);
    }

    i64 querySum(int rt,int l,int r,int ql,int qr){//查询区间和
        if(ql<=l&&r<=qr) return tree[rt].sum;
        pushdown(rt,l,r);
        int md=(l+r)>>1;
        i64 res=0;
        if(ql<=md) res+=querySum(rt<<1,l,md,ql,qr);
        if(qr>md) res+=querySum(rt<<1|1,md+1,r,ql,qr);
        return res;
    }

    i64 queryMax(int rt,int l,int r,int ql,int qr){//查询区间最值
        if(ql<=l&&r<=qr) return tree[rt].mx;
        pushdown(rt,l,r);
        int md=(l+r)>>1;
        i64 res=NINF;
        if(ql<=md) res=max(res,queryMax(rt<<1,l,md,ql,qr));
        if(qr>md) res=max(res,queryMax(rt<<1|1,md+1,r,ql,qr));
        return res;
    }

    i64 queryHistoryMax(int rt,int l,int r,int ql,int qr){//查询区间历史最值
        if(ql<=l&&r<=qr) return tree[rt].hmx;
        pushdown(rt,l,r);
        int md=(l+r)>>1;
        i64 res=NINF;
        if(ql<=md) res=max(res,queryHistoryMax(rt<<1,l,md,ql,qr));
        if(qr>md) res=max(res,queryHistoryMax(rt<<1|1,md+1,r,ql,qr));
        return res;
    }

public://对外接口区
    explicit SegTreeBeats(const vector<i64>&a):n((int)a.size()-1),tree((n<<2)+5){
        build(a,1,1,n);
    }

    void rangeAdd(int l,int r,i64 value){rangeAdd(1,1,n,l,r,value);}
    void rangeChmin(int l,int r,i64 value){rangeChmin(1,1,n,l,r,value);}
    i64 querySum(int l,int r){return querySum(1,1,n,l,r);}
    i64 queryMax(int l,int r){return queryMax(1,1,n,l,r);}
    i64 queryHistoryMax(int l,int r){return queryHistoryMax(1,1,n,l,r);}
};

void ktn(){
    int n;
    cin>>n;
    HLD hld(n,1);
    rep(i,1,n-1){
        int u,v;
        cin>>u>>v;
        hld.addEdge(u,v);
    }
    for(int i=1;i<=n;i++) cin>>hld.w[i];
    hld.build();
    vector<int>data(n+1);
    for(int i=1;i<=n;i++) data[hld.dfn[i]]=hld.w[i];
    SegTreeBeats seg(data);
    auto &fa=hld.fa;
    auto &siz=hld.siz;
    auto &top=hld.top;
    auto &dep=hld.dep;
    auto &dfn=hld.dfn;
    auto updateP=[&](int u,int t)->void {
        int p=dfn[u];
        int x=seg.querySum(p,p);
        int d=t-x;
        seg.rangeAdd(p,p,d);
    };
    auto queryPathSum=[&](int u,int v)->int {
        int res=0;
        while(top[u]!=top[v]){
            if(dep[top[u]]<dep[top[v]]) swap(u,v);
            res+=seg.querySum(dfn[top[u]],dfn[u]);
            u=fa[top[u]];
        }
        if(dep[u]>dep[v]) swap(u,v);
        res+=seg.querySum(dfn[u],dfn[v]);
        return res;
    };
    auto queryPathMax=[&](int u,int v)->int {
        int res=MN;
        while(top[u]!=top[v]){
            if(dep[top[u]]<dep[top[v]]) swap(u,v);
            res=max(res,seg.queryMax(dfn[top[u]],dfn[u]));
            u=fa[top[u]];
        }
        if(dep[u]>dep[v]) swap(u,v);
        res=max(res,seg.queryMax(dfn[u],dfn[v]));
        return res;
    };
    int q;
    cin>>q;
    while(q--){
        string op;
        int u,v;
        cin>>op>>u>>v;
        if(op=="CHANGE") updateP(u,v);
        else if(op=="QMAX") cout<<queryPathMax(u,v)<<endl;
        else if(op=="QSUM") cout<<queryPathSum(u,v)<<endl;
    }
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}