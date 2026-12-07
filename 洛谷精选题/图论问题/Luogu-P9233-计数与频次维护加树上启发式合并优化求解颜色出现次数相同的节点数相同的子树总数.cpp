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
    // P9233,统计每种颜色的节点个数都相同的子树的个数
    vector<int>col;//cnt[u]:节点u的颜色
    vector<int>cnt;//cnt[c]:当前统计范围内颜色c出现的次数
    vector<int>freq;//freq[k]:当前统计范围内出现次数为k的颜色树
    int dif;//当前统计范围内有多少k满足freq[k]>0,dif=1时则该子树合法,ans+1
    int ans;//每种颜色的节点个数都相同的子树的个数

   DSUOT(int n,int s):n(n),s(s),tr(n+1),sz(n+1),big(n+1){
        col.assign(n+1,0);
        cnt.assign(n+1,0);
        freq.assign(n+1,0);
        dif=0;
        ans=0;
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

    void setCol(int u,int c){//节点u染色c
        col[u]=c;
    }

    void modify(int c,int d){//加入/删除一个颜色为c的节点,d为1加入,为-1删除
        // 若颜色为c的节点原本出现了x次,则颜色c的出现次数将变为x+1
        // 此时freq[x+1]++,若x>0,则freq[x]--
        // 若某频次的颜色数从1变为0,则dif--,若某频次的颜色数从0变为1,则dif++
        // 删除一个颜色c的节点反向进行类似操作
        int x=cnt[c];
        if(x>0){
            freq[x]--;
            if(freq[x]==0) dif--;
        }
        cnt[c]+=d;
        int nx=cnt[c];
        if(nx>0){
            freq[nx]++;
            if(freq[nx]==1) dif++;
        }
    }

    void modifySub(int u,int d){//更新u的子树信息
        modify(col[u],d);
        for(int v:tr[u]) modifySub(v,d);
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
        modify(col[u],1);
        for(int v:tr[u]){
            if(v!=big[u]) modifySub(v,1);
        }
        if(dif==1) ans++;
        if(!keep) modifySub(u,-1);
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
    rep(i,1,n){
        int c,f;
        cin>>c>>f;
        hmt.setCol(i,c);
        if(f!=0) hmt.add(f,i);
    }
    hmt.solve();
    cout<<hmt.ans;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}