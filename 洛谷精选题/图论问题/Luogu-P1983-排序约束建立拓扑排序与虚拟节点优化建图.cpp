// #pragma GCC optimize("O3")
//KTN code
#include<bits/stdc++.h>
#define int long long int
#define pii pair<int,int>
#define pque priority_queue 
#define umap unordered_map
#define uset unordered_set
#define fixout(x) fixed<<setprecision(x)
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
#define endl '\n'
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
    int n,m;
    cin>>n>>m;
    vector<vector<pii>>tu(n+m+5);//每个车次都要1个虚拟点
    // 对于每个车次区间i,起始区间中每个未停靠点等级必须比停靠点等级低,考虑未停靠点->停靠点
    // 直接建边不可,建立一虚拟点n+i,起始区间中每个未停靠点连接虚拟点t->n+i,边权设为1,虚拟点连接每个停靠点n+i->p,边权设为0
    // 建图后拓扑排序最长路即为答案
    vector<int>in(n+m+5);
    vector<int>dp(n+m+5);
    rep(i,1,m){
        int s;
        cin>>s;
        vecin(int,a,s);
        vector<bool>vis(n+1);
        for(int x:a) vis[x]=true;
        int v=n+i;
        rep(j,a[0],a[s-1]){
            if(vis[j]){
                tu[v].push_back({j,0});
                in[j]++;
            }
            else{
                tu[j].push_back({v,1});
                in[v]++;
            }
        }
    }
    rep(i,1,n) dp[i]=1;
    queue<int>q;
    rep(i,1,n+m){
        if(in[i]==0) q.push(i);
    }
    int ans=0;
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(auto[v,w]:tu[u]){
            dp[v]=max(dp[v],dp[u]+w);
            in[v]--;
            if(in[v]==0) q.push(v);
        }
    }
    rep(i,1,n) ans=max(ans,dp[i]);
    cout<<ans;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}