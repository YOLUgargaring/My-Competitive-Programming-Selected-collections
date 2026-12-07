// Problem ID: Luogu P4244
// Problem Link: https://www.luogu.com.cn/problem/P4244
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

struct SCC_VBCC{//Tarjan算法求割点/点双连通分量/构建圆方树
    int n,m;//点数/边数
    int tim;//DFS计时器
    vector<vector<pair<int,int>>>tu;//原无向图tu[u]:{v,id}
    vector<int>dfn;//dfn[u]:节点u第一次被DFS访问的时间戳
    vector<int>low;//low[u]:节点u能回溯到的最早栈中节点的时间戳
    int cutcnt;//割点数
    vector<bool>cut;//cut[u]:标记点u是否为割点
    vector<pair<int,int>>stk;//边栈
    int vbcnt;//点双连通分量数
    vector<vector<int>>vbccnd;//点双连通分量列表
    vector<int>vis;//分量编号去重,避免同一点反复加入同一点双连通分量
    vector<vector<int>>rst;//圆方树

    SCC_VBCC(int n):n(n),m(0),tim(0),vbcnt(0),cutcnt(0),
                    tu(n+1),dfn(n+1),low(n+1),cut(n+1),vis(n+1){}

    void add(int u,int v){//向图中添加一边u-v
        if(u==v) return;
        m++;
        tu[u].push_back({v,m});
        tu[v].push_back({u,m});
    }

    void Tarjan(int u,int fa){//核心Tarjan算法递归求解割点与边双连通分量,fa为父边编号
        dfn[u]=low[u]=++tim;
        int son=0;//子树数量
        for(auto [v,id]:tu[u]){
            if(!dfn[v]){
                son++;
                stk.push_back({u,v});
                Tarjan(v,id);
                low[u]=min(low[u],low[v]);
                if(low[v]>=dfn[u]){//一个点双连通分量已闭合
                    if(fa!=-1) cut[u]=1;
                    vbcnt++;
                    vbccnd.push_back({});
                    while(1){//持续弹出边栈栈顶边直到树边u-v,这些边构成一个完整的VBCC
                        auto [x,y]=stk.back();
                        stk.pop_back();
                        if(vis[x]!=vbcnt){
                            vis[x]=vbcnt;
                            vbccnd.back().push_back(x);
                        }
                        if(vis[y]!=vbcnt){
                            vis[y]=vbcnt;
                            vbccnd.back().push_back(y);
                        }
                        if(x==u&&y==v) break;
                    }
                }
            }
            else if(id!=fa&&dfn[v]<dfn[u]){//只把指向祖先的回边压栈
                stk.push_back({u,v});
                low[u]=min(low[u],dfn[v]);
            }
        }
        if(fa==-1&&son>=2) cut[u]=1;
    }

    void build(){//求无向图中的割点与点双连通分量
        for(int i=1;i<=n;i++){
            if(!dfn[i]){
                Tarjan(i,-1);
                if(tu[i].empty()){//孤立的单个点也为一个点双连通分量
                    vbcnt++;
                    vbccnd.push_back({i});
                }
            }
        }
    }

    bool isCut(int u){//查询节点u是否为割点,需先调用build()
        return cut[u];
    }

    vector<int> getCuts(){//按节点编号从小到大返回所有割点,需先调用build()
        vector<int>res;
        for(int i=1;i<=n;i++){
            if(cut[i]){
                cutcnt++;
                res.push_back(i);
            }
        }
        return res;
    }

    vector<vector<int>> getAllVBCC(){//返回所有点双连通分量,需先调用build()
        return vbccnd;
    }

    void buildRST(){//构建原图的圆方树,需先调用build()
        rst.assign(n+vbcnt+1,{});
        int i=1;
        for(auto&bcc:vbccnd){
            for(int u:bcc){
                rst[n+i].push_back(u);
                rst[u].push_back(n+i);
            }
            i++;
        }
    }
};

void ktn(){
    // 对原图构建圆方树,圆方树一条边连接圆点和方点,一个方点对应原图的一个点双,即一个桥或简单环结构
    // 考虑采用类似树形DP求直径的方法分别处理圆点和方点所在点双结构
    // 对于圆点u,设dp[u]为从该圆点u出发能到达的某个原图顶点的最大最短距离
    // 对于方点B,设dp[B]为从其父圆点p出发进入该点双及其下方支路能到达的点的最大最短距离
    // 对于圆点的合并可以基本与树形DP求直径一样,当圆点u处理完一个子方点B时:
    // 类似求树的直径步骤,ans=max{ans,dp[u]+dp[B]},dp[u]=max(dp[u],dp[B])
    // 当方点所在点双为桥时,点双只有两个点,方点B父圆点为p,另一个圆点为v
    // 可直接dp[B]=dp[v]+1,1即为原图中桥的长度,然后更新ans=max{ans,dp[B]}
    // 当方点所在点双为环时,设环大小为k,p为方点B父圆点,环顺序为a[0]=p,a[1]...a[k-1]
    // 环顺序可由环内节点在跑Tarjan时的dfn序得出,设h[i]为挂在环上点a[i]的支路深度
    // h[0]=0,h[i]=dp[a[i]],父圆点对应的其它点双需父圆点自己合并,否则可能重复计入其它支路
    // 环上a[i],a[j]两点距离为min{|i-j|,k-|i-j|},向父圆点需要传递max(i:1->k-1){h[i]+min(i,k-i)}
    // 对于环内直径更新,ans=max{ans,max(0≤i<j<k){h[i]+h[j]+min{|i-j|,k-|i-j|}}},枚举i,j的复杂度为O(k^2),需要优化
    // h[]已O(k)求出,考虑将环复制一遍变成2k长度的链,对于j<i的下标,只考虑1≤i-j<(k/2),这样i-j即为i-j在环上的最短距离
    // 此时对于原来的max(0≤i<j<k){h[i]+h[j]+min{|i-j|,k-|i-j|}},候选变为h[i mod k]+h[j mod k]+i-j
    // h[i mod k]+i为枚举到当前i的已知值,只需要知道满足条件的j的h[j mod k]+j的最大值 -> 考虑单调队列/滑动窗口最大值维护
    // 单调队列维护最近半环内最大的h[j mod k]+j,即可接近O(k)时间复杂度求出直径更新的最大候选值
    int n,m;
    cin>>n>>m;
    SCC_VBCC G(n);
    while(m--){
        int t;
        cin>>t;
        vecin(int,a,t);
        rep(i,0,t-2) G.add(a[i],a[i+1]);
    }
    G.build();
    G.buildRST();
    vector<vector<int>>rst=G.rst;
    vector<int>dp(rst.size());
    int ans=0;
    auto dfs=[&](auto&&dfs,int u,int fa)->void {
        if(u<=n){//圆点合并不同点双的支路
            for(int v:rst[u]){
                if(v==fa) continue;
                dfs(dfs,v,u);
                ans=max(ans,dp[u]+dp[v]);
                dp[u]=max(dp[u],dp[v]);   
            }
            return;
        }
        else{
            vector<int>bcc=G.vbccnd[u-n-1];//方点u对应点双vbccnd[u-n-1]
            int k=bcc.size();
            if(k==1) return;
            sort(all(bcc),[&](int x,int y){//仙人掌中的环内节点按dfn排序即为环序
                return G.dfn[x]<G.dfn[y];
            });
            rotate(bcc.begin(),find(all(bcc),fa),bcc.end());//父圆点旋转至首位
            rep(i,1,k-1) dfs(dfs,bcc[i],u);//各子圆点下方的支路深度
            if(k==2){//方点为桥,父圆点到子圆点距离为1
                dp[u]=dp[bcc[1]]+1;
                ans=max(ans,dp[u]);
                return;
            }
            vector<int>h(k);
            rep(i,1,k-1){
                h[i]=dp[bcc[i]];
                dp[u]=max(dp[u],h[i]+min(i,k-i));
            }
            deque<int>dq;//单调队列维护h[j mod k]+j
            rep(i,0,2*k-1){//2倍环长枚举
                while(!dq.empty()&&i-dq.front()>k/2) dq.pop_front();//i-j距离超过k/2
                if(!dq.empty()){
                    int j=dq.front();//最大值候选
                    ans=max(ans,h[i%k]+h[j%k]+i-j);
                }
                while(!dq.empty()&&h[dq.back()%k]-dq.back()<=h[i%k]-i) dq.pop_back();//非优值弹出
                dq.push_back(i);
            }
        }
    };
    dfs(dfs,1,0);
    cout<<ans;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}