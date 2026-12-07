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

struct DSUOT{//树上启发式合并DSU on Tree
    int n,s;//点数,根节点
    vector<vector<int>>tr;//邻接表图
    vector<int>sz;//sz[u]:u的子树大小
    vector<int>big;//big[u]:u的重儿子,子节点中子树大小最大的
    // 维护信息
    vector<int>f;
    vector<int>m;
    priority_queue<pii>pq;


    // 实例化
    DSUOT(int n,int s):n(n),s(s),tr(n+1),sz(n+1),big(n+1){
        f.assign(n+1,0);
        m.assign(n+1,1);
        pq={};
    }

    // 添树边u-v
    void addEdge(int u,int v){
        tr[u].push_back(v);
    }

    // 预处理每个节点的重儿子,树上启发式合并基本操作
    void dfsi(int u){
        sz[u]=1;
        for(int v:tr[u]){
            dfsi(v);
            sz[u]+=sz[v];
            if(sz[v]>sz[big[u]]) big[u]=v;
        }
    }

    // 维护信息处理↓
    // 
    int add(int u){
        return f[u]*(2*m[u]+1);
    }

    int sub(int u){
        return f[u]*(2*m[u]-1);
    }

    void pqin(int u){
        if(m[u]) pq.push({sub(u),u});
    }

    void addSub(int u){
        pqin(u);
        for(int v:tr[u]){
            addSub(v);
        }
    }

    void clearpq(){
        while(!pq.empty()) pq.pop();
    }
    // 维护信息处理↑

    // 根据问题定义的树上启发式合并核心DFS,keep决定处理节点u的子树后是否保留该子树的维护信息
    void dfs(int u,bool keep){
        // 先处理节点u的轻儿子dfs(v,false),计算轻子树答案,结束后清除贡献
        // 再处理节点u的重儿子dfs(big[u],true),计算重子树答案,保留贡献
        // 接着合并当前节点u,重新加入轻儿子贡献,更新维护的总答案
        // 最后若keep==false则删除u的子树的贡献,否则保留
        for(int v:tr[u]){
            if(v!=big[u]) dfs(v,false);
        }
        if(big[u]!=0) dfs(big[u],true);
        for(int v:tr[u]){
            if(v!=big[u]){
                // 加入轻儿子贡献
                addSub(v);
            }
        }
        // 合并当前节点u与更新维护的答案
        while(!pq.empty()){
            auto [w,v]=pq.top();
            if(w<=add(u)) break;
            pq.pop();
            m[u]++;
            m[v]--;
            if(m[v]) pq.push({sub(v),v});
        }
        pqin(u);
        if(!keep){
            // 清除子树贡献
            clearpq();
        }
    }

    // 根据问题跑树上启发式合并
    void solve(){
        dfsi(s);
        dfs(s,1);
    }
};

void ktn(){
    int n;
    cin>>n;
    DSUOT hmt(n,1);
    // 设一节点u负责的任务数为m[u],若一节点v要将一项任务转移至其祖先节点u
    // 则对应的疲劳值总数将增加add(u)=f[u](m[u]+1)^2-f[u](m[u]^2)=f[u](2m[u]+1)
    // 对应的疲劳值总数将减少sub(v)=f[v](m[v]^2)-f[v](m[v]-1)^2=f[v](2m[v]-1)
    // 当且仅当sub(v)>add(u)时才会使疲劳值总数下降
    // 固定节点u,考虑从其子树接管任务时,从子树某个节点拿走任务的收益为sub(v),代价为add(u)
    // add(u)固定,所以肯定要选sub(v)最大的那个,如果最大的sub(v)都无法大于add(u),则子树其它节点也不可能带来正收益
    // 任务只能向祖先节点转移,对于u的子树中无法带来正收益的v仍可以在以后给u的祖先节点带来正收益
    // 因此每个节点只需考虑当前可完成的子树范围内的优化,其祖先节点在处理时仍可以继续选择其子树节点优化 -> 自底向上贪心
    // 所以对于每个节点u的子树处理,需找出对应最大的sub(v),若能带来正收益则v对应的m[v]--,m[u]++
    // v作为最大候选被删除,若m[v]仍>0,则可加回候选 -> 查找最大,取走最大候选,可重新插入 -> 大根堆维护
    // 优先考虑重子树贡献,采用树上启发式合并处理每个子树的贡献
    rep(i,2,n){
        int fa;
        cin>>fa;
        hmt.addEdge(fa,i);
    }
    rep(i,1,n) cin>>hmt.f[i];
    hmt.solve();
    int ans=0;
    rep(i,1,n) ans+=hmt.f[i]*hmt.m[i]*hmt.m[i];
    cout<<ans;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}