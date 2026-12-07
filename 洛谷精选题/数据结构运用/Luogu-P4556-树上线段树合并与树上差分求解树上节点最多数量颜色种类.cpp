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

struct SegMergeTree{//线段树合并Segment Tree Merge on Tree
    constexpr static int J=20;
    int n;//树的节点数
    int C;//值域最大值
    int maxNode;//最多分配给线段树的节点池数
    int offset;//应对负数下标的偏移量
    vector<vector<int>>tr;
    vector<array<int,J>>fa;//节点i的第2^j个祖先
    vector<int>dep;//节点i的深度
    vector<int>rt;
    int cnt;
    vector<int>ls;
    vector<int>rs;
    // 维护信息↓
    vector<int>mx;//区间最大值差分数组
    vector<int>mxid;//区间最大值的最小编号
    vector<int>ans;//最终对于每个节点的答案

    SegMergeTree(int n,int C,int maxNode):n(n),C(C),maxNode(maxNode){
        rt.assign(n+5,0);
        tr.assign(n+5,{});
        cnt=0;
        fa.assign(n+5,{});
        dep.assign(n+5,0);
        ls.assign(maxNode+1,0);
        rs.assign(maxNode+1,0);
        // 
        mx.assign(maxNode+1,0);
        mxid.assign(maxNode+1,0);
        ans.assign(n+5,0);
    }

    void addEdge(int u,int v){
        tr[u].push_back(v);
        tr[v].push_back(u);
    }

    void pushup(int p){
        if(mx[ls[p]]<mx[rs[p]]){
            mx[p]=mx[rs[p]];
            mxid[p]=mxid[rs[p]];
        }
        else{
            mx[p]=mx[ls[p]];
            mxid[p]=mxid[ls[p]];
        }
    }

    void rangeAdd(int &p,int l,int r,int pos,int v){//区间修改
        if(!p) p=++cnt;
        if(l==r){
            mx[p]+=v;
            mxid[p]=l;
            return;
        }
        int mid=(l+r)/2;
        if(pos<=mid){
            int lc=ls[p];
            rangeAdd(lc,l,mid,pos,v);
            ls[p]=lc;
        }
        else{
            int rc=rs[p];
            rangeAdd(rc,mid+1,r,pos,v);
            rs[p]=rc;
        }
        pushup(p);
    }

    int merge(int a,int b,int l,int r){//合并操作
        if(!a||!b) return a|b;
        if(l==r){
            mx[a]+=mx[b];
            mxid[a]=l;
            return a;
        }
        int mid=(l+r)/2;
        ls[a]=merge(ls[a],ls[b],l,mid);
        rs[a]=merge(rs[a],rs[b],mid+1,r);
        pushup(a);
        return a;
    }

    void bulidlca(int u){
        for(int i=1;i<J;i++) fa[u][i]=fa[fa[u][i-1]][i-1];
        for(int v:tr[u]){
            if(v==fa[u][0]) continue;
            dep[v]=dep[u]+1;
            fa[v][0]=u;
            bulidlca(v);
        }
    }

    int queryLCA(int u,int v){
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

    void solve(int u){
        for(int v:tr[u]){
            if(v==fa[u][0]) continue;
            solve(v);
            rt[u]=merge(rt[u],rt[v],1,C);
        }
        ans[u]=mxid[rt[u]];
        if(mx[rt[u]]==0) ans[u]=0;
    }
};

void ktn(){
    int n,m;
    cin>>n>>m;
    static int C=100000;
    auto log2=[&](int x)->int {
        int res=0;
        while((1<<res)<x) res++;
        return res;
    };
    int maxNode=4*m*(log2(C)+1)+5;
    // 每一种救济粮看作一种颜色,考虑树上差分思想,设d[u][c]为节点u上颜色c的差分值
    // 则每个节点都需要维护一个颜色计数的差分数组,最后累加至父节点,但必然MLE
    // 为每个节点维护一棵权值线段树,线段树下标为颜色编号
    // 定义rt[u]为节点u对应的权值线段树根节点,每次救济粮发放将差分操作写入对应节点的线段树,所有操作处理完后再向根节点合并
    // 设两个颜色差分数组A、B,若希望统计两个数组合并的结果只需将对应位置数值相加即可
    // 线段树合并即将两颗权值线段树对应颜色的值逐项相加,对于线段树合并操作,分以下3种情况:
    // 1.若其中一棵线段树为空,则可直接返回非空的树
    // 2.若两树都非空且到达叶子节点,则叶子节点对应的颜色若一样,则直接累加差分计数
    // 3.若两树非空且处于非叶子节点,则分别递归合并左右儿子
    // 所以,倒序dfs序枚举整棵树节点,对应每个节点u,先处理其所有子节点,将每个子节点的线段树合并进rt[u]
    // 此时rt[u]已代表整个子树的差分总和,再查询根节点所维护的最大颜色计数记录答案
    SegMergeTree seg(n,C,maxNode);
    rep(i,1,n-1){
        int u,v;
        cin>>u>>v;
        seg.addEdge(u,v);
    }
    seg.bulidlca(1);
    rep(i,1,m){
        int x,y,z;
        cin>>x>>y>>z;
        seg.rangeAdd(seg.rt[x],1,C,z,1);
        seg.rangeAdd(seg.rt[y],1,C,z,1);
        int l=seg.queryLCA(x,y);
        seg.rangeAdd(seg.rt[l],1,C,z,-1);
        int lfa=seg.fa[l][0];
        seg.rangeAdd(seg.rt[lfa],1,C,z,-1);
    }
    seg.solve(1);
    rep(i,1,n) cout<<seg.ans[i]<<endl;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}