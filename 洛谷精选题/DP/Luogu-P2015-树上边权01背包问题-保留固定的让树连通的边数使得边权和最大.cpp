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

void ktn(){
    int n,q;
    cin>>n>>q;
    vector<vector<pii>>tu(n+1);
    vecgrid(int,dp,n+1,n+1,0);//dp[u][i]:节点u的子树保留i条边时的最大边权和
    // dp[u][i]=max(v∈tu[u];j:1->min{q,size(u)};k:0->min{j-1,size(v)}){dp[u][j],dp[v][k]+dp[u][j-k-1]+w(u,v)}
    // size(u)为u的子树的边树,需保留u->v边,所以从dp[u][j-k-1]转移且k<=j-1
    // 边只能被选一次,01背包,转移过程j,k倒叙枚举
    vector<int>sz(n+1);
    rep(i,1,n-1){
        int u,v,w;
        cin>>u>>v>>w;
        tu[u].push_back({v,w});
        tu[v].push_back({u,w});
    }
    auto dfs=[&](auto self,int u,int fa)->void {
        for(auto [v,w]:tu[u]){
            if(v==fa) continue;
            self(self,v,u);
            sz[u]+=sz[v]+1;
            irep(j,min(q,sz[u]),1){
                irep(k,min(j-1,sz[v]),0){
                    dp[u][j]=max(dp[u][j],dp[v][k]+dp[u][j-k-1]+w);
                }
            }
        }
    };
    dfs(dfs,1,0);
    cout<<dp[1][q]<<endl;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}