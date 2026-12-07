/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1700 | CLIST: NaN */
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define db long double
#define endl '\n'
#define pii pair<int,int>
#define tri tuple<int,int,int>
#define fr first
#define sc second
#define td third
#define prque priority_queue 
#define unmap unordered_map
#define unset unordered_set
#define all(x) x.begin(),x.end()
#define rep(x,n,t) for(int i=x;i<n;i+=t)
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
#define Tcase 0

using namespace std;

/*=============...solving...=============*/
void solve(){
    int n,m;
    cin>>n>>m;
    string s;
    cin>>s;
    vector<vector<int>>tu(n+1);
    vector<int>in(n+1);
    vector<int>pt(n+1);
    vector<vector<int>>dp(n+1,vector<int>(27));//走至路径上第i个节点时字母j出现的最大次数
    for(int i=1;i<=n;i++){
        pt[i]=s[i-1]-'a'+1;
        dp[i][pt[i]]++;
    }
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        tu[u].push_back(v);
        in[v]++;
    }
    queue<int>q;
    for(int i=1;i<=n;i++){
        if(in[i]==0) q.push(i);
    }
    int inq=0;//在队列中的点数
    while(!q.empty()){
        int u=q.front();
        q.pop();
        in[u]=-1;
        inq++;
        for(int v:tu[u]){
            for(int i=1;i<=26;i++){
                pt[v]==i?dp[v][i]=max(dp[v][i],dp[u][i]+1):dp[v][i]=max(dp[v][i],dp[u][i]);
            }
            in[v]--;
            if(in[v]==0) q.push(v);
        }
    }
    int ans=-1;
    if(inq<n){//有环
        cout<<ans;
        return;
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=26;j++) ans=max(ans,dp[i][j]);
    }
    cout<<ans;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    if(Tcase) cin>>T;
	while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/