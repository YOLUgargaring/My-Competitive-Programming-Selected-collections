// #pragma GCC optimize("O3")
//KTN code
#include<bits/stdc++.h>
// #define int long long int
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
// constexpr int LMX=LLONG_MAX;
// constexpr int LMN=LLONG_MIN;
constexpr double eps=1e-6;
// constexpr int BIG=1e18;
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
    // vector<int>rt;
    int cnt;
    vector<int>ls;
    vector<int>rs;
    // 维护信息↓
    vector<int>w;
    vector<int>up;//上行段线段树根节点
    vector<int>down;//下行段线段树根节点
    vector<int>sum;//差分计数维护
    vector<int>ans;

    SegMergeTree(int n,int C,int maxNode,int offset):n(n),C(C),maxNode(maxNode),offset(offset){
        // rt.assign(n+5,0);
        tr.assign(n+5,{});
        cnt=0;
        fa.assign(n+5,{});
        dep.assign(n+5,0);
        ls.assign(maxNode+1,0);
        rs.assign(maxNode+1,0);
        // 
        w.assign(n+5,0);
        up.assign(n+5,0);
        down.assign(n+5,0);
        sum.assign(maxNode+1,0);
        ans.assign(n+5,0);
    }

    void addEdge(int u,int v){
        tr[u].push_back(v);
        tr[v].push_back(u);
    }

    void pushup(int p){
        // 
    }

    void updateP(int &p,int l,int r,int pos,int v){//单点修改
        if(!p) p=++cnt;
        if(l==r){
            sum[p]+=v;
            return;
        }
        int mid=(l+r)/2;
        if(pos<=mid) updateP(ls[p],l,mid,pos,v);
        else updateP(rs[p],mid+1,r,pos,v);
        // pushup(p);
    }

    int queryP(int p,int l,int r,int pos){//单点查询
        if(!p) return 0;
        if(l==r) return sum[p];
        int mid=(l+r)/2;
        if(pos<=mid) return queryP(ls[p],l,mid,pos);
        else return queryP(rs[p],mid+1,r,pos);
    }

    int merge(int a,int b,int l,int r){//合并操作
        if(!a||!b) return a|b;
        if(l==r){
            sum[a]+=sum[b];
            return a;
        }
        int mid=(l+r)/2;
        ls[a]=merge(ls[a],ls[b],l,mid);
        rs[a]=merge(rs[a],rs[b],mid+1,r);
        // pushup(a);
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
            up[u]=merge(up[u],up[v],1,C);
            down[u]=merge(down[u],down[v],1,C);
        }
        int pu=dep[u]+w[u]+offset;
        int pd=w[u]-dep[u]+offset;
        ans[u]=queryP(up[u],1,C,pu)+queryP(down[u],1,C,pd);
    }
};

void ktn(){
    int n,m;
    cin>>n>>m;
    static int C=600000;
    auto log2=[&](int x)->int {
        int res=0;
        while((1<<res)<x) res++;
        return res;
    };
    int maxNode=4*m*(log2(C)+1)+5;
    // 设一名玩家从s出发沿着树上唯一路径到达t,则玩家被节点u观察到的条件为该玩家路径经过u且到达u时间为w[u]
    // 设l=LCA(s,t),则路径s→t可拆为上行段s→l(包含l)和下行段l→t(不包含l)
    // 若u位于上行段,则从s到u的时间为dep[s]-dep[u],则需满足dep[s]-dep[u]=w[u]即dep[s]=dep[u]+w[u]
    // 若u位于下行段,则从s到u的时间dep[s]+dep[u]-2dep[l],则需满足dep[s]+dep[u]-2dep[l]=w[u]即dep[s]-2dep[l]=w[u]-dep[u]
    // 所以对于上行段只需关注dep[s],对于下行段只需关注dep[s]-2dep[l]
    // 此问题同P4556为在树上各节点放置若干事件,每个事件对应一个键值的问题,将子树事件汇总,就可统计该子树中某个键值的出现次数
    // 考虑采用线段树合并处理,分别对上行段和下行段构造事件
    // 对于上行段,设up[u][k]为在节点u上键值k的差分值 -> 对于路径s→t,l=LCA(s,t),dep[s]作为键值
    // 则对于上行段的线段树,上行段包含l,对应差分操作为up[s][dep[s]]++,up[fa[l]][dep[s]]--
    // 对于下行段,设down[u][k]为节点u上键值k的差分值 -> 对于路径s→t,l=LCA(s,t),dep[s]-2dep[l]作为键值
    // 则对于下行段的线段树,下行段不包含l,对应差分操作为down[t][dep[s]-2dep[l]]++,down[l][dep[s]-2dep[l]]--
    // 完成子树线段树合并后,up[u][dep[s]]统计了起点深度为dep[s]且上行段经过u的玩家数量
    // 查询up[u][dep[u]+w[u]]即为节点u对应的上行段的答案
    // 同理,对于下行段,查询down[u][w[u]-dep[u]]即为节点u对应的下行段的答案
    // 将两部分答案贡献相加,节点u对应的答案即为ans[u]=up[u][dep[u]+w[u]]+down[u][w[u]-dep[u]]
    int offset=n+1;//对于下行段键值k=dep[s]-2dep[l]可能为负数
    SegMergeTree segt(n,C,maxNode,offset);
    rep(i,1,n-1){
        int u,v;
        cin>>u>>v;
        segt.addEdge(u,v);
    }
    segt.bulidlca(1);
    rep(i,1,n) cin>>segt.w[i];
    rep(i,1,m){
        int s,t;
        cin>>s>>t;
        int l=segt.queryLCA(s,t);
        // 上行段
        segt.updateP(segt.up[s],1,C,segt.dep[s]+offset,1);
        segt.updateP(segt.up[segt.fa[l][0]],1,C,segt.dep[s]+offset,-1);
        // 下行段
        int k=segt.dep[s]-segt.dep[l]*2;
        segt.updateP(segt.down[t],1,C,k+offset,1);
        segt.updateP(segt.down[l],1,C,k+offset,-1);
    }
    segt.solve(1);
    rep(i,1,n) cout<<segt.ans[i]<<" ";
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}