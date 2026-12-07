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
    // P13900,每个子树中每个节点点权与另一个与其点权差值最小的点的点权的差值平方和
    vector<int>a;//节点点权
    multiset<int>st;//当前统计的所有值,呈一有序多重集
    int sum;//当前集合中所有元素的贡献之和
    vector<int>ans;//ans[u]:节点u的子树对应的答案

    // 实例化
    DSUOT(int n,int s):n(n),s(s),tr(n+1),sz(n+1),big(n+1){
        sum=0;
        a.assign(n+1,0);
        ans.assign(n+1,0);
    }

    // 添树边u-v
    void add(int u,int v){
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

    void insertNode(int x){//对当前维护的多重集插入元素x
        // 对于一个有序多重集S,设在插入x前其相邻元素局部结构为...≤l≤r≤...
        // 插入x后变为...≤l≤x≤r≤...,插入x后l,r的贡献可能发生变化,也会加上x的新贡献
        // 所以一次插入只需维护l,x,r这3个元素的贡献,每次插入需要几乎常数时间贡献更新
        // 对于一个多重集中的元素其左右相邻元素称为邻居,设w[t]为元素t与其差值最小邻居的差值平方和
        // 全局维护一个sum=∑(t∈S){w[t]},每次插入元素时只更新受到影响的元素l,x,r
        // 设l的左邻居为L,右邻居为R,插入x前,l的更新old_l=min{(l-L)^2,(l-R)^2},插入x后变为new_l=min{(l-L)^2,(l-x)^2}
        // r同理,旧贡献为old_r=min{(r-L)^2,(r-R)^2},插入x后新贡献变为new_r=min{(r-L)^2,(r-x)^2}
        // 对于x,其左右邻居只能是l,r,所以其新增贡献只能是w[x]=min{(x-l)^2,(x-r)^2}
        // 所以一次插入对sum的更新即为sum=sum-old_l+new_l-old_r+new_r+w[x],对于邻居不存在的情况做边界特殊处理
        auto sq=[&](int x,int y)->int {
            return (x-y)*(x-y);
        };
        auto best=[&](int dl,bool hasl,int dr,bool hasr)->int {
            if(!hasl&&!hasr) return 0;
            if(!hasl) return dr;
            if(!hasr) return dl;
            return min(dl,dr);
        };
        auto itx=st.insert(x);
        auto l=(itx==st.begin()?st.end():prev(itx));
        auto r=next(itx);
        // 更新左邻居l的贡献
        if(l!=st.end()){
            auto ll=(l==st.begin()?st.end():prev(l));
            int oldl=best(ll!=st.end()?sq(*l,*ll):0,ll!=st.end(),r!=st.end()?sq(*l,*r):0,r!=st.end());
            int newl=best(ll!=st.end()?sq(*l,*ll):0,ll!=st.end(),sq(*l,x),true);
            sum+=newl-oldl;
        }
        // 更新右邻居r的贡献
        if(r!=st.end()){
            auto rr=next(r);
            int oldr=best(l!=st.end()?sq(*r,*l):0,l!=st.end(),rr!=st.end()?sq(*r,*rr):0,rr!=st.end());
            int newr=best(sq(*r,x),true,rr!=st.end()?sq(*r,*rr):0,rr!=st.end());
            sum+=newr-oldr;
        }
        // 加上新元素x的贡献
        int wx=best(l!=st.end()?sq(x,*l):0,l!=st.end(),r!=st.end()?sq(x,*r):0,r!=st.end());
        sum+=wx;
    }

    void addSub(int u){//更新u的子树信息
        insertNode(a[u]);
        for(int v:tr[u]) addSub(v);
    }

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
        insertNode(a[u]);
        ans[u]=sum;
        if(!keep){
            // 清除子树贡献
            st.clear();
            sum=0;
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
    // 题目人话,求解ans[u]=∑(x∈T(u)){min(y∈T(u),y≠x){(a[x]-a[y])^2}}
    // 即对于子树中的每一个节点找到子数中另一个与其点权差值最小的节点将点权做差平方,将这样的结果累加至子树作为ans[u]
    // 求以每个节点u为根的子树的ans[u]
    DSUOT hmt(n,1);
    rep(i,2,n){
        int f;
        cin>>f;
        hmt.add(f,i);
    }
    rep(i,1,n) cin>>hmt.a[i];
    hmt.solve();
    rep(i,1,n) cout<<hmt.ans[i]<<endl;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}